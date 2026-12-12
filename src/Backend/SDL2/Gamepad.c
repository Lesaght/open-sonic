#include "Gamepad.h"
#include "Storage.h"
#include "../Joypad.h"

// Bindings are kept in their own file so an old settings.bin never changes
// the meaning of a controller button. -1 (stored as 0xFFFF) = unbound.
static int buttons[PadCount] = {-1, -1, -1, -1,
	SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_B, SDL_CONTROLLER_BUTTON_START};
static SDL_bool bindings_loaded = SDL_FALSE;
static SDL_GameController *controller = NULL;
static int last_button = -1;
static Uint32 next_scan;
static SDL_bool gamepad_ready = SDL_FALSE;

static const uint8_t action_bits[PadCount] = {
	JPAD_LEFT, JPAD_RIGHT, JPAD_UP, JPAD_DOWN, JPAD_A, JPAD_B, JPAD_START
};

static void OpenFirstController(void)
{
	int count = SDL_NumJoysticks();
	for (int i = 0; i < count; i++) {
		if (!SDL_IsGameController(i)) continue;
		SDL_GameController *opened = SDL_GameControllerOpen(i);
		if (opened) { controller = opened; return; }
	}
	// Controllers can be paired/mapped after the device-added event on iOS.
	// Retry once a second so a missed event does not leave the pad dead.
	next_scan = SDL_GetTicks() + 1000;
}

static void ScanController(void)
{
	if (!gamepad_ready || controller) return;
	if (next_scan && !SDL_TICKS_PASSED(SDL_GetTicks(), next_scan)) return;
	OpenFirstController();
}

void Gamepad_Init(void)
{
	// Optional subsystem: if the platform has no controller support, keep
	// keyboard/touch input working instead of failing the whole startup.
	if (SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER) < 0) {
		SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Gamepads unavailable: %s", SDL_GetError());
		return;
	}
	SDL_GameControllerEventState(SDL_ENABLE);
	gamepad_ready = SDL_TRUE;
	OpenFirstController();
	Gamepad_LoadButtons();
}

void Gamepad_Quit(void)
{
	if (controller) {
		SDL_GameControllerClose(controller);
		controller = NULL;
	}
}

void Gamepad_Event(const SDL_Event *event)
{
	if (!event) return;
	switch (event->type) {
	case SDL_CONTROLLERDEVICEADDED:
		// Use the joystick index to open the new controller, but do not
		// steal an existing one (e.g. a second pad connected mid-game).
		if (!controller && SDL_IsGameController(event->cdevice.which))
			controller = SDL_GameControllerOpen(event->cdevice.which);
		break;
	case SDL_CONTROLLERDEVICEREMOVED: {
		if (!controller) break;
		SDL_Joystick *joystick = SDL_GameControllerGetJoystick(controller);
		if (!joystick || SDL_JoystickInstanceID(joystick) != event->cdevice.which) break;
		SDL_GameControllerClose(controller);
		controller = NULL;
		OpenFirstController();
		break;
	}
	case SDL_CONTROLLERBUTTONDOWN:
		last_button = event->cbutton.button;
		break;
	default:
		break;
	}
}

uint8_t Gamepad_GetState(void)
{
	uint8_t bits = 0;
	ScanController();
	if (!controller) return bits;

	if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_DPAD_LEFT)) bits |= JPAD_LEFT;
	if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) bits |= JPAD_RIGHT;
	if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_DPAD_UP)) bits |= JPAD_UP;
	if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_DPAD_DOWN)) bits |= JPAD_DOWN;

	const Sint16 deadzone = 8000;
	Sint16 axis_x = SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTX);
	Sint16 axis_y = SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTY);
	if (axis_x < -deadzone) bits |= JPAD_LEFT;
	else if (axis_x > deadzone) bits |= JPAD_RIGHT;
	if (axis_y < -deadzone) bits |= JPAD_UP;
	else if (axis_y > deadzone) bits |= JPAD_DOWN;

	if (!bindings_loaded) Gamepad_LoadButtons();
	for (int i = 0; i < PadCount; i++) {
		if (buttons[i] >= 0 && SDL_GameControllerGetButton(controller, (SDL_GameControllerButton)buttons[i]))
			bits |= action_bits[i];
	}
	// X is the classic Mega Drive C button: another jump/activate button.
	if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_X)) bits |= JPAD_C;
	return bits;
}

int Gamepad_IsConnected(void)
{
	ScanController();
	return controller != NULL;
}

const char *Gamepad_Name(void)
{
	return controller ? SDL_GameControllerName(controller) : NULL;
}

int Gamepad_GetButton(PadAction action)
{
	if (action < 0 || action >= PadCount) return -1;
	if (!bindings_loaded) Gamepad_LoadButtons();
	return buttons[action];
}

int Gamepad_SetButton(PadAction action, int button)
{
	if (action < 0 || action >= PadCount) return 0;
	if (button < 0 || button >= SDL_CONTROLLER_BUTTON_MAX) return 0;
	if (!bindings_loaded) Gamepad_LoadButtons();
	if (buttons[action] == button) return 1;
	// A button already used by another action swaps places, like the keyboard
	// bindings do, instead of leaving two actions on the same button.
	for (int other = 0; other < PadCount; other++) {
		if (other != (int)action && buttons[other] == button)
			buttons[other] = buttons[action];
	}
	buttons[action] = button;
	Gamepad_SaveButtons();
	return 1;
}

void Gamepad_ResetButtons(void)
{
	buttons[PadLeft] = buttons[PadRight] = buttons[PadUp] = buttons[PadDown] = -1;
	buttons[PadJump] = SDL_CONTROLLER_BUTTON_A;
	buttons[PadSpin] = SDL_CONTROLLER_BUTTON_B;
	buttons[PadPause] = SDL_CONTROLLER_BUTTON_START;
	bindings_loaded = SDL_TRUE;
	Gamepad_SaveButtons();
}

void Gamepad_LoadButtons(void)
{
	Uint16 data[1 + PadCount];
	if (Storage_Read("padmap.bin", data, sizeof(data)) && data[0] == 1) {
		for (int i = 0; i < PadCount; i++) {
			int button = data[i + 1] == 0xFFFF ? -1 : (int)data[i + 1];
			if (button >= SDL_CONTROLLER_BUTTON_MAX) continue;
			int duplicate = 0;
			for (int j = 0; j < i; j++) duplicate |= button >= 0 && buttons[j] == button;
			if (!duplicate) buttons[i] = button;
		}
	}
	bindings_loaded = SDL_TRUE;
}

void Gamepad_SaveButtons(void)
{
	Uint16 data[1 + PadCount];
	data[0] = 1;
	for (int i = 0; i < PadCount; i++)
		data[i + 1] = buttons[i] < 0 ? 0xFFFF : (Uint16)buttons[i];
	Storage_Write("padmap.bin", data, sizeof(data));
}

const char *Gamepad_ButtonName(int button)
{
	switch (button) {
	case -1: return "NONE";
	case SDL_CONTROLLER_BUTTON_A: return "A";
	case SDL_CONTROLLER_BUTTON_B: return "B";
	case SDL_CONTROLLER_BUTTON_X: return "X";
	case SDL_CONTROLLER_BUTTON_Y: return "Y";
	case SDL_CONTROLLER_BUTTON_BACK: return "BACK";
	case SDL_CONTROLLER_BUTTON_GUIDE: return "HOME";
	case SDL_CONTROLLER_BUTTON_START: return "START";
	case SDL_CONTROLLER_BUTTON_LEFTSTICK: return "LSTICK";
	case SDL_CONTROLLER_BUTTON_RIGHTSTICK: return "RSTICK";
	case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: return "LB";
	case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: return "RB";
	case SDL_CONTROLLER_BUTTON_DPAD_UP: return "UP";
	case SDL_CONTROLLER_BUTTON_DPAD_DOWN: return "DOWN";
	case SDL_CONTROLLER_BUTTON_DPAD_LEFT: return "LEFT";
	case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: return "RIGHT";
	default: return "BUTTON";
	}
}

int Gamepad_TakePressedButton(void)
{
	int button = last_button;
	last_button = -1;
	return button;
}

void Gamepad_DiscardPressedButton(void)
{
	last_button = -1;
}

void Gamepad_Rumble(Uint16 low, Uint16 high, Uint32 length_ms)
{
#if SDL_VERSION_ATLEAST(2, 0, 14)
	if (controller) SDL_GameControllerRumble(controller, low, high, length_ms);
#else
	(void)low; (void)high; (void)length_ms;
#endif
}
