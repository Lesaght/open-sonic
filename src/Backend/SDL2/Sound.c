#include "../Sound.h"

#include "SDL.h"
#include <mpg123.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AUDIO_RATE 44100
#define AUDIO_CHANNELS 2
#define AUDIO_SAMPLES 1024
#define MAX_SFX_CHANNELS 16
#define SFX_GAIN 2

typedef struct MusicTrack
{
	uint8_t id;
	const char *filename;
	int loop;
} MusicTrack;

typedef struct SoundEffect
{
	int16_t *pcm;
	size_t frames;
} SoundEffect;

typedef struct SfxPlayback
{
	uint8_t id;
	size_t position;
	int active;
} SfxPlayback;

static const MusicTrack music_tracks[] = {
	{0x81, "1-02. Green Hill Zone.mp3", 1},
	{0x82, "1-05. Labyrinth Zone.mp3", 1},
	{0x83, "1-03. Marble Zone.mp3", 1},
	{0x84, "1-06. Star Light Zone.mp3", 1},
	{0x85, "1-04. Spring Yard Zone.mp3", 1},
	{0x86, "1-07. Scrap Brain Zone.mp3", 1},
	{0x87, "1-16. Invincibility.mp3", 1},
	{0x88, "1-15. Extra Life.mp3", 0},
	{0x89, "1-13. Special Stage.mp3", 1},
	{0x8A, "1-01. Title .mp3", 1},
	{0x8B, "1-11. Ending.mp3", 1},
	{0x8C, "1-09. Boss.mp3", 1},
	{0x8D, "1-10. Final Zone.mp3", 1},
	{0x8E, "1-08. Act Clear!.mp3", 0},
	{0x8F, "1-18. Game Over.mp3", 0},
	{0x90, "1-19. Continue.mp3", 0},
	{0x91, "1-12. Staff Roll.mp3", 1},
	{0x92, "1-17. Drowning.mp3", 0},
	{0x93, "1-14. Emerald Acquired .mp3", 0},
};

static const uint8_t sfx_ids[] = {
	0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7,
	0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF,
	0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
	0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
	0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7,
	0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
	0xD0, 0xE1,
};

static SDL_AudioDeviceID audio_device;
static int music_percent = 100, effects_percent = 100;

void Sound_SetLevels(int music, int effects)
{
	if (audio_device) SDL_LockAudioDevice(audio_device);
	music_percent = music;
	effects_percent = effects;
	if (audio_device) SDL_UnlockAudioDevice(audio_device);
}

/* The game thread owns the decoder and RWops. Only buffered PCM and the
 * playback cursor are shared with the device callback, under the SDL lock. */
#define MUSIC_BUFFER_FRAMES 16384
#define DECODE_FRAMES 2048

typedef struct MusicStream
{
	const MusicTrack *track;
	SDL_RWops *file;
	mpg123_handle *decoder;
	int16_t pcm[MUSIC_BUFFER_FRAMES][AUDIO_CHANNELS];
	size_t read_pos, queued;
	unsigned quarter;
	int eof, produced;
} MusicStream;

static MusicStream *background, *jingle;
static uint8_t base_music;
static int invincible_music, fast_music, drowning_music, sound_paused;
static int mpg123_ready;
static SoundEffect sound_effects[256];
static SfxPlayback sfx_channels[MAX_SFX_CHANNELS];
static size_t next_sfx_channel;

static int16_t ClampSample(int32_t sample)
{
	if (sample > 32767) return 32767;
	if (sample < -32768) return -32768;
	return (int16_t)sample;
}

static int IsZoneMusic(uint8_t id)
{
	return (id >= bgm_GHZ && id <= bgm_SBZ) || id == bgm_FZ;
}

static void AudioCallback(void *userdata, Uint8 *stream, int length)
{
	(void)userdata;
	if (length <= 0) return;
	SDL_memset(stream, 0, (size_t)length);
	if (sound_paused) return;

	int16_t *output = (int16_t*)stream;
	size_t output_frames = (size_t)length / (sizeof(int16_t) * AUDIO_CHANNELS);
	for (size_t i = 0; i < output_frames; ++i)
	{
		MusicStream *music = jingle && (jingle->queued || !jingle->eof) ? jingle : background;
		if (!music || !music->queued) break;
		size_t pos = music->read_pos;
		size_t next = music->queued > 1 ? (pos + 1) % MUSIC_BUFFER_FRAMES : pos;
		for (int c = 0; c < AUDIO_CHANNELS; ++c)
			*output++ = (music->pcm[pos][c] * (4 - (int)music->quarter) +
				music->pcm[next][c] * (int)music->quarter) / 4;

		unsigned step = 4 + (fast_music && IsZoneMusic(music->track->id));
		unsigned advance = (music->quarter + step) / 4;
		music->quarter = (music->quarter + step) % 4;
		if (advance > music->queued) advance = (unsigned)music->queued;
		music->read_pos = (pos + advance) % MUSIC_BUFFER_FRAMES;
		music->queued -= advance;
	}

	/* Mix effects over the music. SDL serializes this callback with audio-device locks. */
	output = (int16_t*)stream;
	if (music_percent != 100)
		for (size_t i = 0; i < output_frames * AUDIO_CHANNELS; i++)
			output[i] = (int16_t)(output[i] * music_percent / 100);
	for (size_t channel = 0; channel < MAX_SFX_CHANNELS; ++channel)
	{
		SfxPlayback *playback = &sfx_channels[channel];
		SoundEffect *effect = &sound_effects[playback->id];
		if (!playback->active || effect->pcm == NULL || playback->position >= effect->frames)
		{
			playback->active = 0;
			continue;
		}

		size_t available = effect->frames - playback->position;
		size_t frames = available < output_frames ? available : output_frames;
		for (size_t frame = 0; frame < frames; ++frame)
		{
			size_t source = (playback->position + frame) * AUDIO_CHANNELS;
			size_t target = frame * AUDIO_CHANNELS;
			output[target] = ClampSample(output[target] + effect->pcm[source] * SFX_GAIN * effects_percent / 100);
			output[target + 1] = ClampSample(output[target + 1] + effect->pcm[source + 1] * SFX_GAIN * effects_percent / 100);
		}
		playback->position += frames;
		if (playback->position >= effect->frames)
			playback->active = 0;
	}
}

static const MusicTrack *FindMusicTrack(uint8_t id)
{
	for (size_t i = 0; i < sizeof(music_tracks) / sizeof(music_tracks[0]); ++i)
		if (music_tracks[i].id == id)
			return &music_tracks[i];
	return NULL;
}

static char *BuildAudioPath(const char *relative_path)
{
#if defined(__IPHONEOS__)
	/* On iOS SDL_GetBasePath() returns the app bundle directory, which is
	   where the soundtrack is copied by the Xcode project. */
	char *base_path = SDL_GetBasePath();
	if (base_path == NULL)
		return NULL;

	static const char audio_directory[] = "audio_source/";
	size_t length = strlen(base_path) + sizeof(audio_directory) + strlen(relative_path);
	char *path = (char*)malloc(length);
	if (path != NULL)
		snprintf(path, length, "%s%s%s", base_path, audio_directory, relative_path);
	SDL_free(base_path);
	return path;
#elif defined(__ANDROID__)
	static const char audio_directory[] = "audio_source/";
	size_t length = sizeof(audio_directory) + strlen(relative_path);
	char *path = (char*)malloc(length);
	if (path != NULL)
		snprintf(path, length, "%s%s", audio_directory, relative_path);
	return path;
#else
	char *base_path = SDL_GetBasePath();
	if (base_path == NULL)
		return NULL;

	/* Support both layouts: audio_source next to the executable (release
	   archives) and one directory above it (running bin/SoniCPort from the
	   project root). */
	static const char *const audio_directories[] =
	{
		"audio_source/",
		"../audio_source/",
	};
	char *paths[2] = {NULL, NULL};
	int found = -1;

	for (size_t i = 0; i < 2; ++i)
	{
		const char *audio_directory = audio_directories[i];
		size_t length = strlen(base_path) + strlen(audio_directory) + strlen(relative_path) + 1;
		paths[i] = (char*)malloc(length);
		if (paths[i] == NULL)
			continue;
		snprintf(paths[i], length, "%s%s%s", base_path, audio_directory, relative_path);

		if (found < 0)
		{
			SDL_RWops *test = SDL_RWFromFile(paths[i], "rb");
			if (test != NULL)
			{
				SDL_RWclose(test);
				found = (int)i;
			}
		}
	}

	SDL_free(base_path);

	for (size_t i = 0; i < 2; ++i)
		if ((int)i != found)
			free(paths[i]);

	return found < 0 ? paths[0] : paths[found];
#endif
}

static void CloseStream(MusicStream *music)
{
	if (!music) return;
	if (music->decoder) mpg123_delete(music->decoder);
	if (music->file) SDL_RWclose(music->file);
	free(music);
}

/* Fill at most one ring per update, without doing I/O under the audio lock. */
static void FillStream(MusicStream *music)
{
	if (!music || music->eof) return;
	SDL_LockAudioDevice(audio_device);
	size_t free_frames = MUSIC_BUFFER_FRAMES - music->queued;
	SDL_UnlockAudioDevice(audio_device);
	int16_t pcm[DECODE_FRAMES][AUDIO_CHANNELS];
	unsigned char input[8192];
	while (free_frames)
	{
		size_t count = free_frames < DECODE_FRAMES ? free_frames : DECODE_FRAMES;
		size_t bytes = 0;
		int status = mpg123_read(music->decoder, (unsigned char*)pcm, count * sizeof(*pcm), &bytes);
		size_t frames = bytes / sizeof(*pcm);
		if (frames)
		{
			SDL_LockAudioDevice(audio_device);
			size_t end = (music->read_pos + music->queued) % MUSIC_BUFFER_FRAMES;
			size_t first = MUSIC_BUFFER_FRAMES - end;
			if (first > frames) first = frames;
			memcpy(music->pcm[end], pcm, first * sizeof(*pcm));
			memcpy(music->pcm, pcm + first, (frames - first) * sizeof(*pcm));
			music->queued += frames;
			SDL_UnlockAudioDevice(audio_device);
			music->produced = 1;
			free_frames -= frames;
		}
		if (status == MPG123_NEW_FORMAT || (status == MPG123_OK && frames)) continue;
		if (status == MPG123_NEED_MORE)
		{
			size_t n = SDL_RWread(music->file, input, 1, sizeof(input));
			if (n && mpg123_feed(music->decoder, input, n) == MPG123_OK) continue;
			if (n) break;
		}
		else if (status != MPG123_DONE)
		{
			SDL_Log("Sound: decoding %s: %s", music->track->filename, mpg123_strerror(music->decoder));
			break;
		}
		if (!music->track->loop || !music->produced) break;
		if (SDL_RWseek(music->file, 0, RW_SEEK_SET) < 0 ||
			mpg123_open_feed(music->decoder) != MPG123_OK) break;
		music->produced = 0;
	}
	if (free_frames)
	{
		SDL_LockAudioDevice(audio_device);
		music->eof = 1;
		SDL_UnlockAudioDevice(audio_device);
	}
}

static MusicStream *OpenStream(const MusicTrack *track)
{
	MusicStream *music = calloc(1, sizeof(*music));
	if (!music) return NULL;
	music->track = track;
	char *path = BuildAudioPath(track->filename);
	if (path) music->file = SDL_RWFromFile(path, "rb");
	free(path);
	if (!music->file)
		SDL_Log("Sound: opening %s: %s", track->filename, SDL_GetError());
	else
	{
		music->decoder = mpg123_new(NULL, NULL);
		if (music->decoder &&
			mpg123_param(music->decoder, MPG123_FORCE_RATE, AUDIO_RATE, 0.0) == MPG123_OK &&
			mpg123_format_none(music->decoder) == MPG123_OK &&
			mpg123_format(music->decoder, AUDIO_RATE, MPG123_STEREO, MPG123_ENC_SIGNED_16) == MPG123_OK &&
			mpg123_open_feed(music->decoder) == MPG123_OK)
		{
			FillStream(music);
			if (music->queued) return music;
		}
		SDL_Log("Sound: no PCM for %s (%s)", track->filename,
			music->decoder ? mpg123_strerror(music->decoder) : "decoder allocation failed");
	}
	CloseStream(music);
	return NULL;
}

static void ReplaceStream(MusicStream **slot, MusicStream *music)
{
	SDL_LockAudioDevice(audio_device);
	MusicStream *old = *slot;
	*slot = music;
	SDL_UnlockAudioDevice(audio_device);
	CloseStream(old);
}

static void RefreshBackground(void)
{
	uint8_t id = base_music;
	if (IsZoneMusic(id) || id == bgm_Boss)
	{
		if (drowning_music) id = bgm_Drowning;
		else if (invincible_music && IsZoneMusic(id) && id != bgm_FZ) id = bgm_Invincible;
	}
	if (background && background->track->id == id) return;
	const MusicTrack *track = FindMusicTrack(id);
	ReplaceStream(&background, track ? OpenStream(track) : NULL);
}

void Sound_SetPowerups(int invincible, int fast)
{
	if (!audio_device) return;
	if (invincible_music == invincible)
	{
		SDL_LockAudioDevice(audio_device);
		int unchanged = fast_music == fast;
		SDL_UnlockAudioDevice(audio_device);
		if (unchanged) return;
	}
	invincible_music = invincible;
	SDL_LockAudioDevice(audio_device);
	fast_music = fast;
	SDL_UnlockAudioDevice(audio_device);
	RefreshBackground();
}

void Sound_SetDrowning(int drowning)
{
	if (!audio_device || drowning_music == drowning) return;
	drowning_music = drowning;
	if (drowning) ReplaceStream(&jingle, NULL);
	RefreshBackground();
}

void Sound_SetPaused(int paused)
{
	if (!audio_device) return;
	SDL_LockAudioDevice(audio_device);
	sound_paused = paused;
	SDL_UnlockAudioDevice(audio_device);
}

static int LoadSoundEffect(uint8_t id)
{
	char relative_path[64];
	char *path;
	SDL_AudioSpec source_spec;
	Uint8 *wav_data = NULL;
	Uint32 wav_length = 0;
	SDL_AudioCVT converter;
	int16_t *pcm = NULL;
	Uint32 pcm_length;

	snprintf(relative_path, sizeof(relative_path), "sfx/effect-%02x.wav", id);
	path = BuildAudioPath(relative_path);
	if (path == NULL)
		return -1;
	if (SDL_LoadWAV(path, &source_spec, &wav_data, &wav_length) == NULL)
	{
		fprintf(stderr, "Sound: cannot load effect %02X (%s): %s\n", id, path, SDL_GetError());
		free(path);
		return -1;
	}
	free(path);

	int conversion = SDL_BuildAudioCVT(&converter, source_spec.format, source_spec.channels, source_spec.freq,
		AUDIO_S16SYS, AUDIO_CHANNELS, AUDIO_RATE);
	if (conversion < 0 || wav_length > INT_MAX || (conversion != 0 && wav_length > (Uint32)(INT_MAX / converter.len_mult)))
	{
		fprintf(stderr, "Sound: unsupported effect format for ID %02X\n", id);
		SDL_FreeWAV(wav_data);
		return -1;
	}

	if (conversion == 0)
	{
		pcm_length = wav_length;
		pcm = (int16_t*)malloc(pcm_length);
		if (pcm != NULL)
			memcpy(pcm, wav_data, pcm_length);
	}
	else
	{
		converter.len = (int)wav_length;
		pcm_length = (Uint32)(wav_length * converter.len_mult);
		pcm = (int16_t*)malloc(pcm_length);
		if (pcm != NULL)
		{
			converter.buf = (Uint8*)pcm;
			memcpy(converter.buf, wav_data, wav_length);
			if (SDL_ConvertAudio(&converter) == 0)
				pcm_length = (Uint32)converter.len_cvt;
			else
			{
				free(pcm);
				pcm = NULL;
			}
		}
	}
	SDL_FreeWAV(wav_data);

	if (pcm == NULL || pcm_length == 0 || pcm_length % (sizeof(int16_t) * AUDIO_CHANNELS) != 0)
	{
		fprintf(stderr, "Sound: failed converting effect ID %02X\n", id);
		free(pcm);
		return -1;
	}
	sound_effects[id].pcm = pcm;
	sound_effects[id].frames = pcm_length / (sizeof(int16_t) * AUDIO_CHANNELS);
	return 0;
}

static void PlayEffect(uint8_t id)
{
	if (audio_device == 0 || sound_effects[id].pcm == NULL)
		return;

	SDL_LockAudioDevice(audio_device);
	size_t channel = next_sfx_channel++ % MAX_SFX_CHANNELS;
	sfx_channels[channel].id = id;
	sfx_channels[channel].position = 0;
	sfx_channels[channel].active = 1;
	SDL_UnlockAudioDevice(audio_device);
}

int Sound_Init(const char *rom_path)
{
	(void)rom_path;
	if (mpg123_init() != MPG123_OK)
	{
		fprintf(stderr, "Sound: mpg123 initialization failed\n");
		return -1;
	}
	mpg123_ready = 1;

	SDL_AudioSpec desired;
	SDL_zero(desired);
	desired.freq = AUDIO_RATE;
	desired.format = AUDIO_S16SYS;
	desired.channels = AUDIO_CHANNELS;
	desired.samples = AUDIO_SAMPLES;
	desired.callback = AudioCallback;
	audio_device = SDL_OpenAudioDevice(NULL, 0, &desired, NULL, 0);
	if (audio_device == 0)
	{
		fprintf(stderr, "Sound: cannot open SDL audio device: %s\n", SDL_GetError());
		mpg123_exit();
		mpg123_ready = 0;
		return -1;
	}

	size_t loaded = 0;
	for (size_t i = 0; i < sizeof(sfx_ids) / sizeof(sfx_ids[0]); ++i)
		if (LoadSoundEffect(sfx_ids[i]) == 0)
			++loaded;
	fprintf(stderr, "Sound: loaded %zu/%zu effects\n", loaded, sizeof(sfx_ids) / sizeof(sfx_ids[0]));
	SDL_PauseAudioDevice(audio_device, 0);
	return 0;
}

void Sound_PlayMusic(uint8_t id)
{
	if (audio_device == 0)
		return;
	if (id == 0xE1)
	{
		PlayEffect(id);
		return;
	}

	if (id == bgm_ExtraLife)
	{
		if (drowning_music || !(IsZoneMusic(base_music) || base_music == bgm_Boss || base_music == bgm_SS))
			return;
		ReplaceStream(&jingle, OpenStream(FindMusicTrack(id)));
		return;
	}
	if (id == 0xE0 || id == 0xE4) id = 0;
	else if (!FindMusicTrack(id)) return;
	base_music = id;
	if (!IsZoneMusic(id) && id != bgm_Boss)
	{
		drowning_music = 0;
		Sound_SetPowerups(0, 0);
	}
	ReplaceStream(&jingle, NULL);
	RefreshBackground();
}

void Sound_PlaySfx(uint8_t id)
{
	PlayEffect(id);
}

void Sound_PlaySpecial(uint8_t id)
{
	PlayEffect(id);
}

void Sound_Update(void)
{
	if (!audio_device) return;
	FillStream(background);
	FillStream(jingle);
	SDL_LockAudioDevice(audio_device);
	int finished = jingle && jingle->eof && !jingle->queued;
	SDL_UnlockAudioDevice(audio_device);
	if (finished) ReplaceStream(&jingle, NULL);
}

void Sound_Quit(void)
{
	if (audio_device != 0)
	{
		SDL_CloseAudioDevice(audio_device);
		audio_device = 0;
	}
	CloseStream(background);
	CloseStream(jingle);
	background = jingle = NULL;
	base_music = invincible_music = fast_music = drowning_music = sound_paused = 0;
	for (size_t i = 0; i < sizeof(sfx_ids) / sizeof(sfx_ids[0]); ++i)
	{
		free(sound_effects[sfx_ids[i]].pcm);
		sound_effects[sfx_ids[i]].pcm = NULL;
		sound_effects[sfx_ids[i]].frames = 0;
	}
	memset(sfx_channels, 0, sizeof(sfx_channels));
	if (mpg123_ready)
	{
		mpg123_exit();
		mpg123_ready = 0;
	}
}
