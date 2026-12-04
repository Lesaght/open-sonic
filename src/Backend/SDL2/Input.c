#include "Render.h"
#include "Menu.h"
#include "../Joypad.h"
#include "Game.h"

#if SCP_TOUCH_UI
typedef enum { Pad, Jump, Pause, ControlCount } Control;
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

static SDL_bool InGame(void)
{
	return !demo && (gamemode == GameMode_Level || gamemode == GameMode_Special);
}

static Circle ControlCircle(Control control)
{
	SDL_FRect area = screen_layout.safe;
	float radius = 30 + 4 * control_size;
	float margin = 8;
	if (control == Pad) return (Circle){area.x + margin + radius, area.y + area.h - margin - radius, radius};
	if (control == Pause) return (Circle){area.x + area.w - margin - 14, area.y + margin + 14, 14};
	radius *= 0.80f;
	return (Circle){area.x + area.w - margin - radius, area.y + area.h - margin - radius, radius};
}

static void MoveControl(Control control, float x, float y)
{
	Circle c = ControlCircle(control);
	float dx = (x-c.x)/c.radius, dy = (y-c.y)/c.radius;
	float distance = dx*dx + dy*dy;
	uint8_t bits = 0;
	if (control == Pad) {
		// Retain the thumb's direction even when a drag extends beyond the rim.
		float length = SDL_sqrtf(distance);
		thumb = (SDL_FPoint){dx / SDL_max(1, length), dy / SDL_max(1, length)};
		if (length > 0.19f) {
			if (SDL_fabsf(dx) > SDL_fabsf(dy) * 0.48f) bits |= dx < 0 ? JPAD_LEFT : JPAD_RIGHT;
			if (SDL_fabsf(dy) > SDL_fabsf(dx) * 0.48f) bits |= dy < 0 ? JPAD_UP : JPAD_DOWN;
		}
	} else if (distance <= 1.35f) bits = control == Jump ? JPAD_C : JPAD_START;
	// Latch short button taps between polls. Direction always follows the latest motion.
	if (control != Pad) pending |= bits & ~contacts[control].bits;
	contacts[control].bits = bits;
}

static void FingerEvent(const SDL_TouchFingerEvent *event)
{
	float x = event->x * screen_layout.width, y = event->y * screen_layout.height;
	if (event->type == SDL_FINGERDOWN) {
		if (menu_page != MenuClosed) { Menu_Pointer(x, y); return; }
		if (!InGame()) {
			if (demo || gamemode == GameMode_Sega || gamemode == GameMode_Credits) pending |= JPAD_START;
			return;
		}
		for (int i = 0; i < ControlCount; i++) {
			Circle c = ControlCircle(i);
			float dx = x - c.x, dy = y - c.y;
			if (!contacts[i].held && dx*dx + dy*dy <= c.radius*c.radius * 1.20f) {
				contacts[i] = (Contact){SDL_TRUE, event->fingerId, event->touchId, 0};
				MoveControl(i, x, y);
				return;
			}
		}
	} else {
		for (int i = 0; i < ControlCount; i++) {
			Contact *contact = &contacts[i];
			if (!contact->held || contact->finger != event->fingerId || contact->device != event->touchId) continue;
			if (event->type == SDL_FINGERUP) *contact = (Contact){0};
			else MoveControl(i, x, y);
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
			float angle = (float)(i * 2 * M_PI / Sides);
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

void Input_DrawControls(SDL_Renderer *r)
{
	if (!InGame()) return;
	SDL_Color light = {234, 249, 255, 195}, gold = {255, 211, 82, 235};
	static const int arrows[][3] = {{-1,0,JPAD_LEFT},{1,0,JPAD_RIGHT},{0,-1,JPAD_UP},{0,1,JPAD_DOWN}};
	for (int i = 0; i < ControlCount; i++) {
		Circle c = ControlCircle(i);
		SDL_Color accent = i == Jump ? gold : light;
		Disc(r, c, 0, contacts[i].bits ? (SDL_Color){30, 95, 155, 195} : (SDL_Color){7, 24, 50, 152});
		Disc(r, c, c.radius - 1.4f, accent);
		if (i == Pad) {
			for (int a = 0; a < 4; a++) {
				int dx = arrows[a][0], dy = arrows[a][1];
				Arrow(r, c.x + dx*c.radius*.66f, c.y + dy*c.radius*.66f, dx, dy, c.radius*.14f,
				      contacts[i].bits & arrows[a][2] ? gold : light);
			}
			if (contacts[i].held) { c.x += thumb.x*c.radius*.32f; c.y += thumb.y*c.radius*.32f; }
			c.radius *= .22f;
			Disc(r, c, 0, contacts[i].held ? gold : (SDL_Color){154,200,234,170});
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
#endif

void Input_ClearTouch(void)
{
#if SCP_TOUCH_UI
	SDL_memset(contacts, 0, sizeof(contacts));
	pending = 0;
#endif
}

int Input_HandleEvents(void)
{
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		switch (e.type) {
		case SDL_QUIT: return 1;
		case SDL_KEYDOWN:
			if (!e.key.repeat && (e.key.keysym.sym == SDLK_ESCAPE || e.key.keysym.sym == SDLK_AC_BACK)
			    && menu_page != MenuClosed) Menu_Back();
			break;
		case SDL_WINDOWEVENT:
			if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST || e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
				Input_ClearTouch();
			break;
		case SDL_APP_WILLENTERBACKGROUND: Input_ClearTouch(); break;
#if SCP_TOUCH_UI
		case SDL_FINGERDOWN: case SDL_FINGERMOTION: case SDL_FINGERUP:
			FingerEvent(&e.tfinger);
			break;
#else
		case SDL_MOUSEBUTTONDOWN:
			if (menu_page != MenuClosed && e.button.button == SDL_BUTTON_LEFT) {
				SDL_Window *window = SDL_GetWindowFromID(e.button.windowID);
				int w, h;
				if (!window) break;
				SDL_GetWindowSize(window, &w, &h);
				if (w && h) Menu_Pointer(e.button.x * screen_layout.width / w, e.button.y * screen_layout.height / h);
			}
			break;
#endif
		}
	}
	return 0;
}

uint8_t Input_GetState1(void)
{
	const uint8_t *keys = SDL_GetKeyboardState(NULL);
	uint8_t bits = 0;
	if (keys[SDL_SCANCODE_RETURN]) bits |= JPAD_START;
	if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_Z] || keys[SDL_SCANCODE_SPACE]) bits |= JPAD_A;
	if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_X]) bits |= JPAD_B;
	if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_C]) bits |= JPAD_C;
	if (keys[SDL_SCANCODE_RIGHT]) bits |= JPAD_RIGHT;
	if (keys[SDL_SCANCODE_LEFT]) bits |= JPAD_LEFT;
	if (keys[SDL_SCANCODE_DOWN]) bits |= JPAD_DOWN;
	if (keys[SDL_SCANCODE_UP]) bits |= JPAD_UP;
#if SCP_TOUCH_UI
	for (int i = 0; i < ControlCount; i++) bits |= contacts[i].bits;
	bits |= pending;
	pending = 0;
#endif
	return bits;
}

uint8_t Input_GetState2(void)
{
	return 0;
}
