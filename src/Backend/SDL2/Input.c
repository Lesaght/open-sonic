#include "Render.h"
#include "Menu.h"
#include "Storage.h"
#include "Gamepad.h"
#include "Feedback.h"
#include "../Joypad.h"
#include "Game.h"

// ---------------- Remappable PC controls ----------------
static int key_scancodes[CtrlCount] = {
	SDL_SCANCODE_A,   // left
	SDL_SCANCODE_D,   // right
	SDL_SCANCODE_W,   // look up
	SDL_SCANCODE_S,   // crouch
	SDL_SCANCODE_SPACE, // jump
	SDL_SCANCODE_X,   // spin dash
	SDL_SCANCODE_P    // pause (START)
};
static SDL_bool keys_loaded = SDL_FALSE;
static int last_pressed_scancode = -1;

// Touch overlay preferences. Defaults match the original look and behaviour;
// the menu writes them into settings.bin.
static int touch_opacity = 3;  // 0..3 = 25/50/75/100%
static int touch_mode = 0;     // 0 = D-pad arrows, 1 = virtual stick
static int haptics_on = 1;

int Input_GetOpacity(void) { return touch_opacity; }
void Input_SetOpacity(int value)
{
	touch_opacity = SDL_clamp(value, 0, 3);
}

int Input_GetTouchMode(void) { return touch_mode; }
void Input_SetTouchMode(int value)
{
	touch_mode = SDL_clamp(value, 0, 1);
}

int Input_GetHaptics(void) { return haptics_on; }
void Input_SetHaptics(int value)
{
	haptics_on = value != 0;
	Feedback_Enable(haptics_on);
}

void Input_ResetKeys(void)
{
	key_scancodes[CtrlLeft]   = SDL_SCANCODE_A;
	key_scancodes[CtrlRight]  = SDL_SCANCODE_D;
	key_scancodes[CtrlUp]     = SDL_SCANCODE_W;
	key_scancodes[CtrlDown]   = SDL_SCANCODE_S;
	key_scancodes[CtrlJump]   = SDL_SCANCODE_SPACE;
	key_scancodes[CtrlSpin]   = SDL_SCANCODE_X;
	key_scancodes[CtrlPause]  = SDL_SCANCODE_P;
	keys_loaded = SDL_TRUE;
	Input_SaveKeys();
}

void Input_LoadKeys(void)
{
	Uint16 data[1 + CtrlCount];
	if (Storage_Read("keys.bin", data, sizeof(data)) && data[0] == 1) {
		int used[CtrlCount];
		int count = 0;
		for (int i = 0; i < CtrlCount; i++) {
			int scancode = data[i + 1];
			if (scancode <= SDL_SCANCODE_UNKNOWN || scancode >= SDL_NUM_SCANCODES ||
			    scancode == SDL_SCANCODE_ESCAPE || scancode == SDL_SCANCODE_AC_BACK)
				continue; // Escape must always remain the "back" key.
			int duplicate = 0;
			for (int j = 0; j < count; j++) duplicate |= used[j] == scancode;
			if (duplicate) continue;
			key_scancodes[i] = scancode;
			used[count++] = scancode;
		}
	}
	keys_loaded = SDL_TRUE;
}

void Input_SaveKeys(void)
{
	Uint16 data[1 + CtrlCount];
	data[0] = 1;
	for (int i = 0; i < CtrlCount; i++) data[i + 1] = (Uint16)key_scancodes[i];
	Storage_Write("keys.bin", data, sizeof(data));
}

int Input_GetKey(ControlKey key)
{
	if (!keys_loaded) Input_LoadKeys();
	return (key >= 0 && key < CtrlCount) ? key_scancodes[key] : SDL_SCANCODE_UNKNOWN;
}

int Input_SetKey(ControlKey key, int scancode)
{
	// Escape always stays available as "back", and a key already bound to a
	// different action is swapped instead of leaving two actions on one key.
	if (key < 0 || key >= CtrlCount || scancode <= SDL_SCANCODE_UNKNOWN ||
	    scancode >= SDL_NUM_SCANCODES || scancode == SDL_SCANCODE_ESCAPE ||
	    scancode == SDL_SCANCODE_AC_BACK)
		return 0;
	if (key_scancodes[key] == scancode) return 1;
	if (!keys_loaded) Input_LoadKeys();
	for (int other = 0; other < CtrlCount; other++) {
		if (other != (int)key && key_scancodes[other] == scancode)
			key_scancodes[other] = key_scancodes[key];
	}
	key_scancodes[key] = scancode;
	Input_SaveKeys();
	return 1;
}

const char *Input_GetKeyName(ControlKey key)
{
	if (key < 0 || key >= CtrlCount) return "?";
	if (!keys_loaded) Input_LoadKeys();
	const char *name = SDL_GetKeyName(SDL_GetKeyFromScancode((SDL_Scancode)key_scancodes[key]));
	return (name && *name) ? name : "?";
}

int Input_TakePressedScancode(void)
{
	int scancode = last_pressed_scancode;
	last_pressed_scancode = -1;
	return scancode;
}

void Input_DiscardPressedScancode(void)
{
	last_pressed_scancode = -1;
}

typedef enum {
	Pad = TouchPad, Jump = TouchJump, Pause = TouchPause,
	ControlCount = TouchControlCount
} Control;
typedef struct { float x, y, radius; } Circle;
typedef struct {
	SDL_bool held;
	SDL_FingerID finger;
	SDL_TouchID device;
	uint8_t bits;
} Contact;

static Contact contacts[ControlCount];
static uint8_t pending;
static SDL_FPoint thumb;

static Circle ControlCircle(Control control);

static SDL_bool InGame(void)
{
	return !demo && (gamemode == GameMode_Level || gamemode == GameMode_Special);
}

static Circle DefaultCircle(Control control)
{
	SDL_FRect area = screen_layout.safe;
	float radius = (30 + 4 * control_size) * 0.9f;
	float margin = 8;
	if (control == Pad) return (Circle){area.x + margin + radius, area.y + area.h - margin - radius, radius};
	if (control == Pause) return (Circle){area.x + area.w - margin - 13, area.y + margin + 13, 13};
	radius *= 0.80f;
	return (Circle){area.x + area.w - margin - radius, area.y + area.h - margin - radius, radius};
}

// The player can drag each on-screen button anywhere they like. Positions are
// stored as fractions of the safe area so they survive a resolution change.
static SDL_FPoint layout_pos[ControlCount];
static SDL_bool layout_set[ControlCount];
static SDL_bool layout_loaded = SDL_FALSE;
static int move_control = -1;      // Button being repositioned, or -1.
static SDL_bool move_held;         // A finger is currently dragging it.

void Input_ResetControlLayout(void)
{
	for (int i = 0; i < ControlCount; i++) layout_set[i] = SDL_FALSE;
	move_control = -1;
	move_held = SDL_FALSE;
	layout_loaded = SDL_TRUE;
	Input_SaveControls();
}

void Input_LoadControls(void)
{
	Uint16 data[1 + ControlCount * 2];
	for (int i = 0; i < ControlCount; i++) layout_set[i] = SDL_FALSE;
	if (Storage_Read("controls.bin", data, sizeof(data)) && data[0] == 1) {
		for (int i = 0; i < ControlCount; i++) {
			Uint16 fx = data[1 + i * 2], fy = data[2 + i * 2];
			if (fx > 1000 || fy > 1000) continue;
			layout_pos[i] = (SDL_FPoint){fx / 1000.0f, fy / 1000.0f};
			layout_set[i] = SDL_TRUE;
		}
	}
	layout_loaded = SDL_TRUE;
}

void Input_SaveControls(void)
{
	Uint16 data[1 + ControlCount * 2];
	data[0] = 1;
	for (int i = 0; i < ControlCount; i++) {
		Circle c = ControlCircle((Control)i);
		SDL_FRect area = screen_layout.safe;
		float fx = area.w > 0 ? (c.x - area.x) / area.w : 0.5f;
		float fy = area.h > 0 ? (c.y - area.y) / area.h : 0.5f;
		data[1 + i * 2] = (Uint16)SDL_clamp((int)SDL_roundf(fx * 1000.0f), 0, 1000);
		data[2 + i * 2] = (Uint16)SDL_clamp((int)SDL_roundf(fy * 1000.0f), 0, 1000);
	}
	Storage_Write("controls.bin", data, sizeof(data));
}

static Circle ControlCircle(Control control)
{
	Circle def = DefaultCircle(control);
	SDL_FRect area = screen_layout.safe;
	if (!layout_loaded) Input_LoadControls();
	if (control < 0 || control >= ControlCount || !layout_set[control]) return def;
	float x = area.x + layout_pos[control].x * area.w;
	float y = area.y + layout_pos[control].y * area.h;
	// Keep the whole disc reachable even after a wild drag.
	float r = def.radius;
	x = SDL_clamp(x, area.x + r, area.x + area.w - r);
	y = SDL_clamp(y, area.y + r, area.y + area.h - r);
	return (Circle){x, y, r};
}

int Input_TouchMoveActive(void) { return move_control >= 0; }

void Input_TouchMoveStart(int control)
{
	if (!SCP_TOUCH_UI || control < 0 || control >= ControlCount) return;
	move_control = control;
	move_held = SDL_FALSE;
	Input_ClearTouch();
}

void Input_TouchMoveTo(float x, float y)
{
	if (move_control < 0) return;
	SDL_FRect area = screen_layout.safe;
	Circle c = DefaultCircle((Control)move_control);
	if (area.w <= 0 || area.h <= 0) return;
	float fx = (x - area.x) / area.w, fy = (y - area.y) / area.h;
	fx = SDL_clamp(fx, c.radius / area.w, 1.0f - c.radius / area.w);
	fy = SDL_clamp(fy, c.radius / area.h, 1.0f - c.radius / area.h);
	layout_pos[move_control] = (SDL_FPoint){fx, fy};
	layout_set[move_control] = SDL_TRUE;
}

void Input_TouchMoveNudge(float dx, float dy)
{
	if (move_control < 0) return;
	Circle c = ControlCircle((Control)move_control);
	Input_TouchMoveTo(c.x + dx, c.y + dy);
}

void Input_TouchMoveFinish(void)
{
	if (move_control < 0) return;
	Input_SaveControls();
	move_control = -1;
	move_held = SDL_FALSE;
	Input_ClearTouch();
}

void Input_TouchMoveCancel(void)
{
	move_control = -1;
	move_held = SDL_FALSE;
	Input_ClearTouch();
}

static void MoveControl(Control control, float x, float y)
{
	Circle c = ControlCircle(control);
	float dx = (x-c.x)/c.radius, dy = (y-c.y)/c.radius;
	float distance = dx*dx + dy*dy;
	uint8_t bits = 0;
	if (control == Pad) {
		// Retain the thumb's direction even when a drag extends beyond the rim.
		// Stick mode normalises the full disc so the knob tracks the thumb.
		float length = SDL_sqrtf(distance);
		float scale = touch_mode ? SDL_max(0.0001f, length) : SDL_max(1, length);
		thumb = (SDL_FPoint){dx / scale, dy / scale};
		if (length > 0.19f) {
			if (SDL_fabsf(dx) > SDL_fabsf(dy) * 0.48f) bits |= dx < 0 ? JPAD_LEFT : JPAD_RIGHT;
			if (SDL_fabsf(dy) > SDL_fabsf(dx) * 0.48f) bits |= dy < 0 ? JPAD_UP : JPAD_DOWN;
		}
	} else if (distance <= 1.35f) bits = control == Jump ? JPAD_C : JPAD_START;
	// Latch short button taps between polls. Direction always follows the latest motion.
	if (control != Pad) pending |= bits & ~contacts[control].bits;
	if ((bits & ~contacts[control].bits) && haptics_on)
		Feedback_Tap(0.35f, 30); // Short tick on every newly pressed touch button.
	contacts[control].bits = bits;
}

static void FingerEvent(const SDL_TouchFingerEvent *event)
{
	float x = event->x * screen_layout.width, y = event->y * screen_layout.height;
	// Repositioning a button: the next drag moves it, a tap drops it in place.
	if (move_control >= 0) {
		if (event->type == SDL_FINGERDOWN) {
			move_held = SDL_TRUE;
			Input_TouchMoveTo(x, y);
		} else if (event->type == SDL_FINGERUP) {
			if (move_held) Input_TouchMoveFinish();
			move_held = SDL_FALSE;
		} else if (move_held) {
			Input_TouchMoveTo(x, y);
		}
		return;
	}
	if (event->type == SDL_FINGERDOWN) {
		if (menu_page != MenuClosed) { Menu_Pointer(x, y); return; }
		if (!InGame()) {
			if (demo || gamemode == GameMode_Sega || gamemode == GameMode_Credits) pending |= JPAD_START;
			return;
		}
		// Desktop clicks still navigate menus, but have no gameplay hit targets.
		if (!SCP_TOUCH_UI) return;
		for (int i = 0; i < ControlCount; i++) {
			Circle c = ControlCircle(i);
			float dx = x - c.x, dy = y - c.y;
			if (!contacts[i].held && dx*dx + dy*dy <= c.radius*c.radius * 1.20f) {
				contacts[i] = (Contact){SDL_TRUE, event->fingerId, event->touchId, 0};
				MoveControl(i, x, y);
				if (i == Pad && haptics_on) Feedback_Tap(0.20f, 20);
				return;
			}
		}
	} else {
		for (int i = 0; i < ControlCount; i++) {
			Contact *contact = &contacts[i];
			if (!contact->held || contact->finger != event->fingerId || contact->device != event->touchId) continue;
			if (event->type == SDL_FINGERUP) {
				*contact = (Contact){0};
				if (i == Pad) thumb = (SDL_FPoint){0, 0};
			} else MoveControl(i, x, y);
		}
	}
}

// A triangle fan and an annulus keep the controls round at Retina resolutions.
static void Disc(SDL_Renderer *r, Circle c, float inner, SDL_Color color)
{
	enum { Sides = 48 };
	static SDL_FPoint unit[Sides + 1];
	if (unit[0].x == 0) {
		for (int i = 0; i <= Sides; i++) {
			// M_PI is not exposed by strict C11 in glibc, so spell it out.
			float angle = (float)(i * 2.0 * 3.14159265358979323846 / Sides);
			unit[i] = (SDL_FPoint){SDL_cosf(angle), SDL_sinf(angle)};
		}
	}
	SDL_Vertex vertices[(Sides + 1)*2];
	int indices[Sides*6];
	for (int i = 0; i <= Sides; i++) {
		float dx = unit[i].x, dy = unit[i].y;
		vertices[2*i] = (SDL_Vertex){{c.x + dx*c.radius, c.y + dy*c.radius}, color, {0,0}};
		vertices[2*i+1] = (SDL_Vertex){{c.x + dx*inner, c.y + dy*inner}, color, {0,0}};
		if (i < Sides) {
			int v = 2*i;
			int quad[] = {v, v+1, v+2, v+2, v+1, v+3};
			SDL_memcpy(indices + i*6, quad, sizeof(quad));
		}
	}
	SDL_RenderGeometry(r, NULL, vertices, SDL_arraysize(vertices), indices, SDL_arraysize(indices));
}

static void Arrow(SDL_Renderer *r, float x, float y, int dx, int dy, float size, SDL_Color color)
{
	SDL_Vertex triangle[] = {
		{{x + dx*size, y + dy*size}, color, {0,0}},
		{{x - dx*size/2 - dy*size, y - dy*size/2 + dx*size}, color, {0,0}},
		{{x - dx*size/2 + dy*size, y - dy*size/2 - dx*size}, color, {0,0}}
	};
	SDL_RenderGeometry(r, NULL, triangle, 3, NULL, 0);
}

// The opacity setting scales the overlay's alpha without changing its colours.
static SDL_Color Dim(SDL_Color color)
{
	color.a = (Uint8)(color.a * (touch_opacity + 1) / 4);
	return color;
}

void Input_DrawControls(SDL_Renderer *r)
{
	if (!InGame() && move_control < 0) return;
	SDL_Color light = Dim((SDL_Color){234, 249, 255, 195});
	SDL_Color gold = Dim((SDL_Color){255, 211, 82, 235});
	static const int arrows[][3] = {{-1,0,JPAD_LEFT},{1,0,JPAD_RIGHT},{0,-1,JPAD_UP},{0,1,JPAD_DOWN}};
	for (int i = 0; i < ControlCount; i++) {
		Circle c = ControlCircle(i);
		SDL_Color accent = i == Jump ? gold : light;
		Disc(r, c, 0, Dim(contacts[i].bits ? (SDL_Color){30, 95, 155, 195} : (SDL_Color){7, 24, 50, 152}));
		Disc(r, c, c.radius - 1.4f, accent);
		if (i == move_control) {
			// A gold halo marks the button the next drag will move.
			Disc(r, c, c.radius + 2.5f, gold);
			Disc(r, c, c.radius + 0.5f, Dim((SDL_Color){7, 24, 50, 200}));
		}
		if (i == Pad && touch_mode == 1) {
			// Virtual stick: the knob follows the finger over a plain disc.
			Circle knob = c;
			if (contacts[i].held) {
				knob.x += thumb.x * c.radius * 0.52f;
				knob.y += thumb.y * c.radius * 0.52f;
			}
			knob.radius = c.radius * 0.30f;
			Disc(r, knob, 0, accent);
			Disc(r, knob, knob.radius - 1.2f, Dim((SDL_Color){154, 200, 234, 170}));
		} else if (i == Pad) {
			for (int a = 0; a < 4; a++) {
				int dx = arrows[a][0], dy = arrows[a][1];
				Arrow(r, c.x + dx*c.radius*.66f, c.y + dy*c.radius*.66f, dx, dy, c.radius*.14f,
				      contacts[i].bits & arrows[a][2] ? gold : light);
			}
			if (contacts[i].held) { c.x += thumb.x*c.radius*.32f; c.y += thumb.y*c.radius*.32f; }
			c.radius *= .22f;
			Disc(r, c, 0, contacts[i].held ? gold : Dim((SDL_Color){154,200,234,170}));
		} else if (i == Jump) {
			Arrow(r, c.x, c.y-2, 0,-1,c.radius*.37f,accent);
			SDL_SetRenderDrawColor(r, accent.r, accent.g, accent.b, accent.a);
			SDL_FRect stem = {c.x-c.radius*.13f,c.y,c.radius*.26f,c.radius*.35f};
			SDL_RenderFillRectF(r,&stem);
		} else {
			SDL_SetRenderDrawColor(r, light.r,light.g,light.b,light.a);
			SDL_FRect bars[] = {{c.x-4,c.y-4,2.7f,8},{c.x+1.3f,c.y-4,2.7f,8}};
			SDL_RenderFillRectsF(r,bars,2);
		}
	}
}
void Input_ClearTouch(void)
{
	SDL_memset(contacts, 0, sizeof(contacts));
	pending = 0;
	thumb = (SDL_FPoint){0, 0};
}

int Input_HandleEvents(void)
{
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		Gamepad_Event(&e);
		switch (e.type) {
		case SDL_QUIT: return 1;
		case SDL_KEYDOWN:
			if (!e.key.repeat) {
				last_pressed_scancode = e.key.keysym.scancode;
				if ((e.key.keysym.sym == SDLK_ESCAPE || e.key.keysym.sym == SDLK_AC_BACK)
				    && menu_page != MenuClosed) Menu_Back();
			}
			break;
		case SDL_WINDOWEVENT:
			if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST || e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
				Input_ClearTouch();
			break;
		case SDL_APP_WILLENTERBACKGROUND: Input_ClearTouch(); break;
		case SDL_FINGERDOWN: case SDL_FINGERMOTION: case SDL_FINGERUP:
#if !SCP_TOUCH_UI
			// Indirect trackpads already deliver normal pointer events.
			if (e.tfinger.touchId == SDL_MOUSE_TOUCHID ||
			    SDL_GetTouchDeviceType(e.tfinger.touchId) == SDL_TOUCH_DEVICE_INDIRECT_ABSOLUTE ||
			    SDL_GetTouchDeviceType(e.tfinger.touchId) == SDL_TOUCH_DEVICE_INDIRECT_RELATIVE) break;
#endif
			FingerEvent(&e.tfinger);
			break;
#if !SCP_TOUCH_UI
		case SDL_MOUSEBUTTONDOWN: case SDL_MOUSEBUTTONUP: case SDL_MOUSEMOTION: {
			bool motion = e.type == SDL_MOUSEMOTION;
			if (motion && !(e.motion.state & SDL_BUTTON_LMASK)) break;
			if (!motion && e.button.button != SDL_BUTTON_LEFT) break;
			if ((motion ? e.motion.which : e.button.which) == SDL_TOUCH_MOUSEID) break;
			SDL_Window *window = SDL_GetWindowFromID(motion ? e.motion.windowID : e.button.windowID);
			if (!window) break;
			int w, h;
			SDL_GetWindowSize(window, &w, &h);
			if (w <= 0 || h <= 0) break;
			SDL_TouchFingerEvent pointer = {0};
			pointer.touchId = SDL_MOUSE_TOUCHID;
			pointer.type = motion ? SDL_FINGERMOTION : (e.type == SDL_MOUSEBUTTONDOWN ? SDL_FINGERDOWN : SDL_FINGERUP);
			pointer.x = (float)(motion ? e.motion.x : e.button.x) / w;
			pointer.y = (float)(motion ? e.motion.y : e.button.y) / h;
			FingerEvent(&pointer);
			break;
		}
#endif
		}
	}
	return 0;
}

uint8_t Input_GetState1(void)
{
	const uint8_t *keys = SDL_GetKeyboardState(NULL);
	uint8_t bits = 0;
	// PC controls (remappable): A/D move, W/S look, Space jump, P pause.
	if (!keys_loaded) Input_LoadKeys();
	if (keys[SDL_SCANCODE_RETURN] || keys[key_scancodes[CtrlPause]]) bits |= JPAD_START;
	// Space acts as START on menus/title, but only as jump while playing.
	if (keys[key_scancodes[CtrlJump]] && gamemode != GameMode_Level &&
	    gamemode != GameMode_Special && !demo) bits |= JPAD_START;
	if (keys[key_scancodes[CtrlJump]] || keys[SDL_SCANCODE_Z] || keys[SDL_SCANCODE_C]) bits |= JPAD_A;
	if (keys[key_scancodes[CtrlSpin]]) bits |= JPAD_B;
	if (keys[key_scancodes[CtrlLeft]] || keys[SDL_SCANCODE_LEFT]) bits |= JPAD_LEFT;
	if (keys[key_scancodes[CtrlRight]] || keys[SDL_SCANCODE_RIGHT]) bits |= JPAD_RIGHT;
	if (keys[key_scancodes[CtrlDown]] || keys[SDL_SCANCODE_DOWN]) bits |= JPAD_DOWN;
	if (keys[key_scancodes[CtrlUp]] || keys[SDL_SCANCODE_UP]) bits |= JPAD_UP;
	// An external controller works alongside the keyboard and touch overlay.
	bits |= Gamepad_GetState();
	for (int i = 0; i < ControlCount; i++) bits |= contacts[i].bits;
	bits |= pending;
	pending = 0;
	return bits;
}

uint8_t Input_GetState2(void)
{
	return 0;
}
