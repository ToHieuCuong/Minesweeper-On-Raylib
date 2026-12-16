#define _CRT_SECURE_NO_WARNINGS

#include <raylib.h>
#include <raymath.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define BOLD_ON "\033[1m"
#define BOLD_OFF "\033[22m"

#define RESET_CURSOR_POSITION "\033[H"
#define CLEAR_UNTIL_END "\033[0J"
#define CLEAR_IN_LINE "\033[0K"

#define DEFAULT_TEXT_COLOR "\033[39m"
#define GREEN_TEXT_COLOR "\033[32m"
#define RED_TEXT_COLOR "\033[31m"
#define YELLOW_TEXT_COLOR "\033[33m"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 800

//#define SCREEN_WIDTH 900
//#define SCREEN_HEIGHT 900

#define MAP_WIDTH 750.0f
#define MAP_HEIGHT 600.0f

//#define MAP_WIDTH 850.0f
//#define MAP_HEIGHT 700.0f

#define BELOW_RECTANGLE_SIZE 4.0f

#define MAP_TILE_COLOR_TRANSITION_TIME 0.15f
#define BUTTON_COLOR_TRANSITION_TIME 0.1f
#define BUTTON_DIS_APPEAR_TRANSITION_TIME 1.0f

#define MAP_TILE_EFFECT_FALL_SPEED 30.0f
#define MAP_TILE_EFFECT_DURATION 0.65f
#define MAP_TILE_PREPARE_AND_CLEAR_DURATION 0.75f


#define TIME_STRING_LENGTH 6

//#define CLICK_COOLDOWN 0.5 + MAP_TILE_COLOR_TRANSITION_TIME


#define MAP_TILE_OUTLINE_THICKNESS 1.0f
#define BUTTON_OUTLINE_THICKNESS 2.0f

#define MAX_MAP_SIZE 25
#define MAX_MAP_ROW 25
#define MAX_MAP_COLUMN 25


#define NUMBER_OF_MUSIC 4


#define BOMB_TILE -1
#define EMPTY_TILE 0

#define ALWAYS_DRAW_BOMB 0

Color MAP_TILE_BORDER_COLOR = { 0,0,0,150 };
Color MAP_TILE_REVEALED_COLOR = { 160,155,150, 255};
Color MAP_TILE_FLAGGED_HOVERING_COLOR = { 240,91,85, 255};

Color RE_START_BUTTON_COLOR = { 222,197,167, 255};
Color ENABLE_FLAG_MODE_BUTTON_COLOR = { 100, 100, 100, 255};
Color DISABLE_FLAG_MODE_BUTTON_COLOR = { 255, 81, 81, 255};

using namespace std;

enum GameStates {

	MENU,
	MENU_CLEARING,
	GAME_PREPARING,
	GAME_CLEARING,
	GAME_PLAYING,
	GAME_WON,
	GAME_LOST,


};

enum TileState {

	NONE,
	IS_HOVERING,
	IS_CLICKED,
	IS_CLICKED_AND_HOVERING,
	IS_FLAGGED,
	IS_FLAGGED_AND_HOVERING
};

enum MouseTextureIndex {

	MOUSE_IDLE_TEXTURE,
	MOUSE_LEFT_CLICK_TEXTURE,
	MOUSE_RIGHT_CLICK_TEXTURE
};

//enum ButtonDataIndex {
//
//	INCREASE_BUTTON_INDEX,
//	DECREASE_BUTTON_INDEX,
//	RESTART_BUTTON_INDEX
//
//};

enum ButtonPurpose {

	CHANGE_GAME_STATE,
	CHANGE_VALUE
	

};

enum ButtonData {

	INCREASE_MAP_SIZE,
	DECREASE_MAP_SIZE,
	INCREASE_MUSIC_VOLUME,
	DECREASE_MUSIC_VOLUME,
	ENABLE_FLAG_MODE,
	DISABLE_FLAG_MODE,
	SOUND_EFFECT_VOLUME,
	START_GAME,
	RESTART_GAME,
	BACK_TO_MENU,
	
	END_BUTTON_NOT_USE
};

const char* GameStateText[] = {


	"MENU",
	"MENU_CLEARING",
	"GAME_PREPARING",
	"GAME_CLEARING",
	"GAME_PLAYING",
	"GAME_WON",
	"GAME_LOST",

};

#define NUMBER_OF_BUTTONS END_BUTTON_NOT_USE+1


typedef struct {

	Rectangle RectProperties;
	
	int tileIndex;
	int tileState;

	int tileValue;

	double timeSinceHovering;
	double timeSinceClick;

} Tile;

typedef struct {

	Rectangle mainButton;
	Color buttonColor;

	int buttonState;
	int buttonVisibility;
	double timeSinceClick;
	double timeSinceAppear;

	const char* buttonContent;
	int buttonUtility;
	int buttonData;

} Button;


typedef struct {
	int level;
	int row;
	int column;

	int correctRevealedTiles;
	int numberOfBombs;

} MapProperties;

typedef struct {

	int GameState;
	int LastGameState;
	double TimeSinceStart;
	double GameTime;
	int FlagMode;

	int MapSize;

	int PlayBackgroundMusic;
	int BackgroundMusicIndex;
} GameVariables;

const char* tileStateText[] = {
	"NONE",
	"IS_HOVERING",
	"IS_CLICKED",
	"IS_CLICKED_AND_HOVERING",
	"IS_FLAGGED",
	"IS_FLAGGED_AND_HOVERING"
};

Tile Tiles[MAX_MAP_ROW][MAX_MAP_COLUMN];

Button Buttons[NUMBER_OF_BUTTONS];

MapProperties MapData;
GameVariables GameVar;

Texture2D MouseTextures[3];

Font NumberOfBombsOnTileFont;
Font GameDetailFont;

Sound Explosion;
Sound Reveal;
Sound Restart;
Sound Clear;
Sound ChangeSetting;
Sound DenyChangingSetting;
Sound RestartButton;
Sound Disappear;
Sound EnableFlag;
Sound DisableFlag;
Sound PlaceFlag;
Sound PickFlag;
Sound GeneralChooseButton;

const char* BackgroundMusicNames[NUMBER_OF_MUSIC] = {
	"HOME - DX7II",
	"Hello Meteor - At Last Light",
	"Hello Meteor - Rushing Green",
	"HOME - Before The Night"
};

Music BackgroundMusic[4];

//int GameState;
//int GameTime;

void SetupTiles(int row, int column) {		

	float rectWidth = MAP_WIDTH / (float) column;
	float rectHeight = MAP_HEIGHT / (float) row;

	//printf(BOLD_ON "Tile size: %f %f\n" BOLD_OFF, rectWidth, rectHeight);
	printf(BOLD_ON "New Game Loaded!\n" BOLD_OFF);
	for (int i = 0; i < row; i++) {

		for (int j = 0; j < column; j++) {

			Tiles[i][j].tileIndex = 0;

			Tiles[i][j].RectProperties.x = ((float) SCREEN_WIDTH - MAP_WIDTH) / 2.0f + (float) j * rectWidth;
			Tiles[i][j].RectProperties.y = ((float) SCREEN_HEIGHT - MAP_HEIGHT) / 2.0f + (float) i * rectHeight;

			Tiles[i][j].RectProperties.width = rectWidth - MAP_TILE_OUTLINE_THICKNESS;
			Tiles[i][j].RectProperties.height = rectHeight - MAP_TILE_OUTLINE_THICKNESS;

			Tiles[i][j].tileState = NONE;
			Tiles[i][j].timeSinceClick = 0;
			Tiles[i][j].timeSinceHovering = 0;
			Tiles[i][j].tileValue = EMPTY_TILE;
		}


	}

}


void SetupNewGame() {
	MapData.column = GameVar.MapSize;
	MapData.row = GameVar.MapSize;


	GameVar.TimeSinceStart = GetTime();
	MapData.correctRevealedTiles = 0;
	MapData.numberOfBombs = 0;
	SetupTiles(MapData.row, MapData.column);

	
}

void TestFontSize(Rectangle currentRect, const char* text, Font currentFont) {


	for (int i = 0; i < 100; i++) {

		Vector2 tempTextVec_1 = MeasureTextEx(currentFont, text, (float) i + 1.0f, 1.0f);
		Vector2 tempTextVec_2 = MeasureTextEx(currentFont, text, (float)i + 2.0f, 1.0f);

		Vector2 textSizeComplement = {

			.x = tempTextVec_2.x - tempTextVec_1.x,
			.y = tempTextVec_2.y - tempTextVec_1.y

		};

		printf("Text Complement %d: %f %f\n", i, textSizeComplement.x, textSizeComplement.y);


	}
	printf("\n");

}

float CalculateTextSize(Button currentButton, float textScaleOffset) {

	Vector2 tempTextVec_1 = MeasureTextEx(GameDetailFont, currentButton.buttonContent, 1.0f, 1.0f);
	Vector2 tempTextVec_2 = MeasureTextEx(GameDetailFont, currentButton.buttonContent, 2.0f, 1.0f);

	float widthComplement = tempTextVec_2.x - tempTextVec_1.x;
	float heightComplement = tempTextVec_2.y - tempTextVec_1.y;
	
	float textSize = 0.0f;
	
	if (currentButton.mainButton.width <= currentButton.mainButton.height)
		textSize = currentButton.mainButton.width / widthComplement;
	else
		textSize = currentButton.mainButton.height / heightComplement;
	//printf("%s {buttonWidth: %f | textWidth: %f}\n\n", currentButton.buttonContent, currentButton.mainButton.width, textVec.x);

	//printf("%s{ ordinalSize_Width: %d, ordinalSize_Height: %d }\n\n", currentButton.buttonContent, ordinalSize_width, ordinalSize_height);

	//TestFontSize(currentButton.mainButton, currentButton.buttonContent, GameDetailFont);

	Vector2 textVec = MeasureTextEx(GameDetailFont, currentButton.buttonContent, textSize, 1.0f);
	Vector2 textPos = {
		.x = currentButton.mainButton.x + currentButton.mainButton.width / 2.0f - textVec.x / 2.0f,
		.y = currentButton.mainButton.y + currentButton.mainButton.height / 2.0f - textVec.y / 2.0f
	};

	if (textPos.y < currentButton.mainButton.y) {

		textSize = textSize - (textVec.y - currentButton.mainButton.height) / heightComplement;

	}

	if (textPos.x < currentButton.mainButton.x) {

		textSize = textSize - (textVec.x - currentButton.mainButton.width) / widthComplement;

	}

	if (textSize < 0.0f)
		textSize = 0.0f;

	return textSize * textScaleOffset;
}

void SetupButtons() {

	Rectangle ChangeDataRec = {
		.x = 0.0f,
		.y = 0.0f,
		.width = 30.0f,
		.height = 30.0f,


	};
	
	Rectangle RestartRec = {
		.x = 0.0f,
		.y = 0.0f,
		.width = 120.0f,
		.height = 35.0f,
	};
	
	Rectangle StartRec = {
		.x = 0.0f,
		.y = 0.0f,
		.width = 240.0f,
		.height = 70.0f,
	};

	Rectangle FlagModeRec = {
		.x = 0.0f,
		.y = 0.0f,
		.width = 45.0f,
		.height = 45.0f,
	};

	Rectangle BackToMenuRec = {
		.x = 0.0f,
		.y = 0.0f,
		.width = 75.0f,
		.height = 45.0f,
	};

	Buttons[INCREASE_MAP_SIZE] = {
		.mainButton = ChangeDataRec,
		.buttonColor = LIGHTGRAY,
		.buttonState = NONE,
		.buttonVisibility = 1,
		.timeSinceClick = 0,
		.timeSinceAppear = 0,
		.buttonContent = ">",
		.buttonUtility = CHANGE_VALUE,
		.buttonData = INCREASE_MAP_SIZE
	};

	Buttons[DECREASE_MAP_SIZE] = {
		.mainButton = ChangeDataRec,
		.buttonColor = LIGHTGRAY,
		.buttonState = NONE,
		.buttonVisibility = 1,
		.timeSinceClick = 0,
		.timeSinceAppear = 0,
		.buttonContent = "<",
		.buttonUtility = CHANGE_VALUE,
		.buttonData = DECREASE_MAP_SIZE
	};
	
	Buttons[START_GAME] = {
		.mainButton = StartRec,
		.buttonColor = RAYWHITE,
		.buttonState = NONE,
		.buttonVisibility = 1,
		.timeSinceClick = 0,
		.timeSinceAppear = 0,
		.buttonContent = "Start",
		.buttonUtility = CHANGE_GAME_STATE,
		.buttonData = START_GAME
	};
	
	Buttons[RESTART_GAME] = {
		.mainButton = RestartRec,
		.buttonColor = RE_START_BUTTON_COLOR,
		.buttonState = NONE,
		.buttonVisibility = 1,
		.timeSinceClick = 0,
		.timeSinceAppear = 0,
		.buttonContent = "Restart",
		.buttonUtility = CHANGE_GAME_STATE,
		.buttonData = RESTART_GAME
	};

	Buttons[ENABLE_FLAG_MODE] = {
		.mainButton = FlagModeRec,
		.buttonColor = ENABLE_FLAG_MODE_BUTTON_COLOR,
		.buttonState = NONE,
		.buttonVisibility = 1,
		.timeSinceClick = 0,
		.timeSinceAppear = 0,
		.buttonContent = "Flag",
		.buttonUtility = CHANGE_VALUE,
		.buttonData = ENABLE_FLAG_MODE
	};
	
	Buttons[DISABLE_FLAG_MODE] = {
		.mainButton = FlagModeRec,
		.buttonColor = DISABLE_FLAG_MODE_BUTTON_COLOR,
		.buttonState = NONE,
		.buttonVisibility = 0,
		.timeSinceClick = 0,
		.timeSinceAppear = 0,
		.buttonContent = "Flag",
		.buttonUtility = CHANGE_VALUE,
		.buttonData = DISABLE_FLAG_MODE
	};
	
	Buttons[BACK_TO_MENU] = {
		.mainButton = FlagModeRec,
		.buttonColor = BLUE,
		.buttonState = NONE,
		.buttonVisibility = 0,
		.timeSinceClick = 0,
		.timeSinceAppear = 0,
		.buttonContent = "Menu",
		.buttonUtility = CHANGE_GAME_STATE,
		.buttonData = BACK_TO_MENU
	};
	

	

}

void ChangeButtonPosition(Button *currentButton, Vector2 newPosition) {

	currentButton->mainButton.x = newPosition.x;
	currentButton->mainButton.y = newPosition.y;

}

void ChangeValue(Button *currentButton) {

	switch (currentButton->buttonData) {

	case INCREASE_MAP_SIZE:


		if (GameVar.MapSize < MAX_MAP_SIZE) {
			PlaySound(ChangeSetting);
			GameVar.MapSize++;
		}
		else
			PlaySound(DenyChangingSetting);
		
		break;
	
	case DECREASE_MAP_SIZE:

		if (GameVar.MapSize > 1) {
			PlaySound(ChangeSetting);
			GameVar.MapSize--;
		}
		else
			PlaySound(DenyChangingSetting);

		break;

	case ENABLE_FLAG_MODE:
		
		Buttons[DISABLE_FLAG_MODE].buttonVisibility = 1;
		Buttons[DISABLE_FLAG_MODE].timeSinceAppear = GetTime() - 1.2;
		currentButton->buttonVisibility = 0;
		GameVar.FlagMode = 1;
		PlaySound(EnableFlag);

		break;
	
	case DISABLE_FLAG_MODE:
		
		Buttons[ENABLE_FLAG_MODE].buttonVisibility = 1;
		Buttons[ENABLE_FLAG_MODE].timeSinceAppear = GetTime() - 1.2;
		currentButton->buttonVisibility = 0;
		GameVar.FlagMode = 0;
		PlaySound(DisableFlag);

		break;


	}


}

void ChangeGameState(Button *currentButton) {
	GameVar.LastGameState = GameVar.GameState;

	switch (currentButton->buttonData) {

	case BACK_TO_MENU:

		PlaySound(GeneralChooseButton);
		currentButton->buttonVisibility = 0;
		Buttons[START_GAME].timeSinceAppear = GetTime() + 1;
		GameVar.GameState = MENU;
		GameVar.TimeSinceStart = GetTime() + 1;
		break;

	case START_GAME:
		
		PlaySound(GeneralChooseButton);
		PlaySound(Clear);
		
		currentButton->buttonVisibility = 0;
		Buttons[BACK_TO_MENU].timeSinceAppear = GetTime() + 3;
		Buttons[ENABLE_FLAG_MODE].timeSinceAppear = GetTime() + 2.5;
		GameVar.GameState = GAME_PREPARING;
		SetupNewGame();
		GameVar.TimeSinceStart = GetTime() + 2;
		break;

	case RESTART_GAME:
		PlaySound(RestartButton);
		PlaySound(Disappear);
		GameVar.TimeSinceStart = GetTime();
		//currentButton->timeSinceAppear = GetTime();
		currentButton->buttonVisibility = 0;
		GameVar.GameState = GAME_CLEARING;
		break;


	}



}

void ChangeButtonData(Button* currentButton, int newData) {

	currentButton->buttonData = newData;

}

void DrawMouse() {
	HideCursor();

	Vector2 mousePosition = GetMousePosition();

	mousePosition.x -= 50.0f;
	mousePosition.y -= 50.0f;


	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
		DrawTextureV(MouseTextures[MOUSE_LEFT_CLICK_TEXTURE], mousePosition, WHITE);		
	else if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
		DrawTextureV(MouseTextures[MOUSE_RIGHT_CLICK_TEXTURE], mousePosition, WHITE);
	else 
		DrawTextureV(MouseTextures[MOUSE_IDLE_TEXTURE], mousePosition, WHITE);
}

void AdjustColorLerpFactor(float* colorLerpFactor, int i, int j) {

	
	if (Tiles[i][j].tileState == IS_CLICKED || Tiles[i][j].tileState == IS_CLICKED_AND_HOVERING) {

		*colorLerpFactor = (float) (GetTime() + 0.01 - Tiles[i][j].timeSinceClick) / (MAP_TILE_COLOR_TRANSITION_TIME + 0.1f);

	}
	else {
		*colorLerpFactor = (float)(GetTime() + 0.01 - Tiles[i][j].timeSinceHovering) / (MAP_TILE_COLOR_TRANSITION_TIME);

		if (*colorLerpFactor > 1.0f) {
			*colorLerpFactor = 1.0f;

			if (Tiles[i][j].tileState == NONE || Tiles[i][j].tileState == IS_FLAGGED || Tiles[i][j].tileState == IS_CLICKED)
				Tiles[i][j].timeSinceHovering = 0;
		}


	}


}


void DrawBomb(Tile tile) {
	

	float circleRad = tile.RectProperties.height / 3.00f;

	Vector2 circlePos = {
		.x = tile.RectProperties.x + tile.RectProperties.width / 2.0f,
		.y = tile.RectProperties.y + tile.RectProperties.height / 2.0f


	};
	
	DrawCircleV(circlePos, circleRad + 1.75f, Fade(BLACK, 0.65f));
	DrawCircleV(circlePos, circleRad, DARKGRAY);
	
	
}

void DrawNumberOnTile(int row, int column) {

	Color textColor[] = {
	BLUE,
	GREEN,
	RED,
	DARKBLUE,
	MAROON,
	SKYBLUE,
	BLACK,
	DARKGRAY


	};

	const char* text = TextFormat("%d", Tiles[row][column].tileValue);

	float textSize = 24.0f * 25.0f / (float)MapData.row;
	float textOutlineSize = textSize + 4.0f;
	Vector2 textSizeInShape = MeasureTextEx(NumberOfBombsOnTileFont, text, textSize, 1.0f);

	Vector2 rectPosition = {
		.x = Tiles[row][column].RectProperties.x,
		.y = Tiles[row][column].RectProperties.y,

	};
	
	Vector2 rectSize= {
		.x = Tiles[row][column].RectProperties.width,
		.y = Tiles[row][column].RectProperties.height,

	};

	Vector2 textPos = {

		.x = rectPosition.x + rectSize.x / 2.0f - textSizeInShape.x / 2.0f,
		.y = rectPosition.y + rectSize.y / 2.0f - textSizeInShape.y / 2.0f


	};

	Vector2 textOutlinePos = {

		.x = rectPosition.x + rectSize.x / 2.0f - textSizeInShape.x / 2.0f - 1.0f,
		.y = rectPosition.y + rectSize.y / 2.0f - textSizeInShape.y / 2.0f - 1.0f


	};

	DrawTextPro(NumberOfBombsOnTileFont, text, textOutlinePos, Vector2{ 0.0f,0.0f }, 0.0f, textOutlineSize, 1.0f, BLACK);
	DrawTextPro(NumberOfBombsOnTileFont, text, textPos, Vector2{ 0.0f,0.0f }, 0.0f, textSize, 1.0f, textColor[Tiles[row][column].tileValue - 1]);




}


void DrawMapTiles() {
	Vector2 rectPosition;

	Vector2 rectSize;

	rectSize.x = Tiles[0][0].RectProperties.width;
	rectSize.y = Tiles[0][0].RectProperties.height;

	Color startColor[] = {
		BLUE,
		GRAY,
		BLUE,
		BLUE,
		MAP_TILE_FLAGGED_HOVERING_COLOR,
		RED
	};

	Color endColor[] = {
		GRAY,
		BLUE,
		MAP_TILE_REVEALED_COLOR,
		MAP_TILE_REVEALED_COLOR,
		RED,
		MAP_TILE_FLAGGED_HOVERING_COLOR		
	};

	Vector2 BelowRectanglePos = {
		.x = (float)SCREEN_WIDTH - MAP_WIDTH,
		.y = (float)SCREEN_HEIGHT - MAP_HEIGHT


	};

	Vector2 BelowRectangleSize = {
		.x = MAP_WIDTH + BELOW_RECTANGLE_SIZE * 2.0f,
		.y = MAP_HEIGHT + BELOW_RECTANGLE_SIZE * 2.0f,


	};

	BelowRectanglePos.x = BelowRectanglePos.x / 2.0f - BELOW_RECTANGLE_SIZE;
	BelowRectanglePos.y = BelowRectanglePos.y / 2.0f - BELOW_RECTANGLE_SIZE;

	DrawRectangleV(BelowRectanglePos, BelowRectangleSize, PINK);

	for (int i = 0; i < MapData.row; i++) {

		for (int j = 0; j < MapData.column; j++) {

			
			rectPosition.x = Tiles[i][j].RectProperties.x;
			rectPosition.y = Tiles[i][j].RectProperties.y;

			float colorLerpFactor = 0.0f;

			//Rectangle outlineRect = {
			//	.x = rectPosition.x - MAP_TILE_OUTLINE_THICKNESS * 0.5f,
			//	.y = rectPosition.y - MAP_TILE_OUTLINE_THICKNESS * 0.5f,
			//	.width = rectSize.x + MAP_TILE_OUTLINE_THICKNESS * 1.5f,
			//	.height = rectSize.y + MAP_TILE_OUTLINE_THICKNESS * 1.5f,

			//};
			//
			Rectangle outlineRect = {
				.x = rectPosition.x - MAP_TILE_OUTLINE_THICKNESS,
				.y = rectPosition.y - MAP_TILE_OUTLINE_THICKNESS,
				.width = rectSize.x + MAP_TILE_OUTLINE_THICKNESS * 2.0f,
				.height = rectSize.y + MAP_TILE_OUTLINE_THICKNESS * 2.0f,

			};

			AdjustColorLerpFactor(&colorLerpFactor, i, j);

			DrawRectangleV(rectPosition, rectSize, ColorLerp(startColor[Tiles[i][j].tileState], endColor[Tiles[i][j].tileState], colorLerpFactor));

			DrawRectangleLinesEx(outlineRect, MAP_TILE_OUTLINE_THICKNESS, MAP_TILE_BORDER_COLOR);
			if ( (ALWAYS_DRAW_BOMB || GameVar.GameState == GAME_LOST) && Tiles[i][j].tileValue == BOMB_TILE)
				DrawBomb(Tiles[i][j]);

			if (Tiles[i][j].tileValue > 0)
				DrawNumberOnTile(i, j);
		}
	}

}

int IsMusicEnded() {

	float length = GetMusicTimeLength(BackgroundMusic[GameVar.BackgroundMusicIndex]);
	float current = GetMusicTimePlayed(BackgroundMusic[GameVar.BackgroundMusicIndex]);

	//printf("length: %f | current: %f\n\n", length, current);

	
	return (current >= length - 1.0f );
}

int IsRestartPossible() {

	return GameVar.GameState == GAME_LOST || GameVar.GameState == GAME_WON;

}

int IsAnimationTimeReady(Tile tile, double elapsedTime) {

	return tile.timeSinceClick && elapsedTime < MAP_TILE_EFFECT_DURATION
		&& (tile.tileState == IS_CLICKED || tile.tileState == IS_CLICKED_AND_HOVERING);


}

void DrawMapTileEffects() {

	for (int i = 0; i < MapData.row; i++) {

		for (int j = 0; j < MapData.column; j++) {
			double elapsedTime = GetTime() - Tiles[i][j].timeSinceClick;

			if(!IsAnimationTimeReady(Tiles[i][j], elapsedTime))
				continue;

			double fallingFactor = 3.75 * 25.0f / (float) MapData.row;

			//if (Tiles[i][j].tileState == IS_CLICKED || Tiles[i][j].tileState == IS_CLICKED_AND_HOVERING ) {
			if (Tiles[i][j].tileValue == BOMB_TILE)
				fallingFactor = -9.65 * 25.0f / (float) MapData.row;

			
			float rotation = (float) (elapsedTime * 0.65) * 360.0f + (float) i * 10.0f + (float)j * 15.0f;


			if (elapsedTime < 0) {
				fallingFactor = 0;
				rotation = 0.0f;
			}

			Rectangle effectRect = Tiles[i][j].RectProperties;


			Vector2 effectRectOrigin = {

				.x = effectRect.width / 2.0f,
				.y = effectRect.height / 2.0f

			};
				
			//Rectangle outlineRect = {
			//	.x = Tiles[i][j].RectProperties.x - MAP_TILE_OUTLINE_THICKNESS * 0.5f,
			//	.y = Tiles[i][j].RectProperties.y - MAP_TILE_OUTLINE_THICKNESS * 0.5f + (float)(elapsedTime * fallingFactor * elapsedTime) * MAP_TILE_EFFECT_FALL_SPEED,
			//	.width = Tiles[i][j].RectProperties.width + MAP_TILE_OUTLINE_THICKNESS * 1.5f,
			//	.height = Tiles[i][j].RectProperties.height + MAP_TILE_OUTLINE_THICKNESS * 1.5f,

			//};

			Rectangle outlineRect = {
				.x = Tiles[i][j].RectProperties.x - MAP_TILE_OUTLINE_THICKNESS,
				.y = Tiles[i][j].RectProperties.y - MAP_TILE_OUTLINE_THICKNESS + (float)(elapsedTime * fallingFactor * elapsedTime) * MAP_TILE_EFFECT_FALL_SPEED,
				.width = Tiles[i][j].RectProperties.width + MAP_TILE_OUTLINE_THICKNESS * 2.0f,
				.height = Tiles[i][j].RectProperties.height + MAP_TILE_OUTLINE_THICKNESS * 2.0f,

			};

			effectRect.x += effectRect.width / 2.0f;
			effectRect.y += effectRect.height / 2.0f;

				
			outlineRect.x += outlineRect.width / 2.0f;
			outlineRect.y += outlineRect.height / 2.0f;


			Vector2 outlineRectOrigin = {

				.x = outlineRect.width / 2.0f,
				.y = outlineRect.height / 2.0f

			};

			effectRect.y += (float) (elapsedTime * fallingFactor * elapsedTime) * MAP_TILE_EFFECT_FALL_SPEED;
			
			DrawRectanglePro(outlineRect, outlineRectOrigin, rotation, Fade(BLACK, 0.7f - (float)elapsedTime/ MAP_TILE_EFFECT_DURATION));
			DrawRectanglePro(effectRect, effectRectOrigin, rotation, Fade(GRAY, 0.9f - (float)elapsedTime / MAP_TILE_EFFECT_DURATION));


			//printf("efffectRect.y: %f\n", effectRect.y);


		}

	}

}

void ShowDebug() {

	DrawRectangleLines(0, 0, SCREEN_WIDTH, 91, BLACK);
	DrawRectangle(0, 0, SCREEN_WIDTH, 90, GOLD);

	const char* tileValueText[] = {
		"BOMB_TILE",
		"EMPTY_TILE"
	};

	for (int i = 0; i < MapData.row; i++) {

		for (int j = 0; j < MapData.column; j++) {

			if (Tiles[i][j].tileState == IS_HOVERING || CheckCollisionPointRec(GetMousePosition(), Tiles[i][j].RectProperties)) {

				DrawText(TextFormat("Tile x[%d] y[%d]", j, i), 10, 10, 20, BLACK);
				DrawText(TextFormat("Time Since Hovering: %0.1lfs", GetTime() - Tiles[i][j].timeSinceHovering), 10, 40, 20, BLACK);
				DrawText(TextFormat("Time Since Click: %0.1lfs", Tiles[i][j].timeSinceClick > 0.0f ? GetTime() - Tiles[i][j].timeSinceClick : 0.0f), 300, 40, 20, BLACK);

				DrawText(TextFormat("Tile State: %s", tileStateText[Tiles[i][j].tileState]), 10, 70, 20, BLACK);
				if (Tiles[i][j].tileValue < 1)
					DrawText(TextFormat("Tile Value: %s", tileValueText[Tiles[i][j].tileValue + 1]), 500, 70, 20, BLACK);
				else
					DrawText(TextFormat("Tile Value: %d", Tiles[i][j].tileValue), 500, 70, 20, BLACK);

			}

		}

	}

}

void DrawBackgroundBoard() {

	Vector2 boardSize = {

		.x = (float)SCREEN_WIDTH,
		.y = (float)(SCREEN_HEIGHT - MAP_HEIGHT - 25.0f) / 2.0f

	};

	Vector2 boardPos = {
		.x = 0.0f,
		.y = (float)SCREEN_HEIGHT - boardSize.y

	};

	float elapsedTime = (float)(GetTime() - GameVar.TimeSinceStart);

	if (GameVar.GameState == MENU)
		elapsedTime += 1.0f;


	float alpha = Clamp(elapsedTime / 0.5f, 0.0f, 1.0f);

	if (GameVar.GameState == MENU)
		alpha = 1.0f - alpha;
	
	if (GameVar.GameState == GAME_PLAYING || 
		GameVar.GameState == GAME_CLEARING || 
		(GameVar.GameState == GAME_PREPARING && (GameVar.LastGameState == GAME_LOST || GameVar.LastGameState == GAME_WON)))
		alpha = 1.0f;
	
	DrawRectangleV(Vector2{ boardPos.x, boardPos.y - 3.0f }, boardSize, Fade(GRAY, alpha));
	DrawRectangleV(boardPos, boardSize, Fade(BEIGE, alpha));



}

void ConvertToTimeString(double seconds, char buffer[9]) {

	int minutes = (int) seconds / 60;
	//int hours = minutes / 60;

	//minutes = minutes - hours * 60;

	int newSeconds = (int) seconds - minutes * 60;

	char timeString[TIME_STRING_LENGTH] = "";
	timeString[TIME_STRING_LENGTH - 1] = '\0';
	int timeArray[] = {minutes, newSeconds };

	for (int i = 0; i < 2; i++) {

		if (timeArray[i] < 10)
			//strcat_s(timeString, sizeof(timeString), "0");
			strcat(timeString, "0");
		
		//sprintf_s(timeString, sizeof(timeString),"%s%d", timeString, timeArray[i]);
		sprintf(timeString,"%s%d", timeString, timeArray[i]);
		
		if (i < 1) {
			//strcat_s(timeString, sizeof(timeString), ":");
			strcat(timeString, ":");
		}
		
	};

	//printf("Time String: %s\n", timeString);

	//strcpy_s(buffer, sizeof(timeString), timeString);
	strcpy(buffer, timeString);


}

int IsGameStarted() {

	return MapData.correctRevealedTiles != 0 && MapData.numberOfBombs != 0;

}

int IsWon() {

	int totalMapTiles = MapData.row * MapData.column;

	return totalMapTiles - MapData.numberOfBombs - MapData.correctRevealedTiles == 0;

}

void DrawTimer() {

	Vector2 timerPosition = {
		.x = (float)5.0f,
		.y = (float)(SCREEN_HEIGHT + MAP_HEIGHT + 25.0f) / 2.0f


	};

	Vector2 timerOutlinePosition = {
		.x = timerPosition.x + 2.0f,
		.y = timerPosition.y + 2.0f,


	};

	char timeString[TIME_STRING_LENGTH];
	float blinkingFactor = 1.0f;

	//double gameTime = 0;

	if (GameVar.GameState == GAME_PLAYING) {
		
		GameVar.GameTime = GetTime() - GameVar.TimeSinceStart;

	}

	if (IsGameStarted()) {
		
		if (GameVar.GameTime > 3599.0f) {

			ConvertToTimeString(3599.0f , timeString);
		}
		else 
			ConvertToTimeString(GameVar.GameTime, timeString);
	}
	else {
		ConvertToTimeString(0, timeString);
		blinkingFactor = (float)fabs( sin( (GetTime() * 2)/1.5 ) );
	}
	
	//printf(CLEAR_IN_LINE "TimeSinceStart: %.3lf\n", GameVar.TimeSinceStart);
	//printf(CLEAR_IN_LINE "GameTime: %.3lf\n", GameVar.GameTime);
	

	DrawTextEx(GameDetailFont, TextFormat("Time: %s", timeString), timerOutlinePosition, 40.0f, 1.5f, BLACK);

	DrawTextEx(GameDetailFont, TextFormat("Time: %s", timeString), timerPosition, 40.0f, 1.5f, Fade(RAYWHITE, blinkingFactor));


}

void DrawLosingText() {


	Vector2 textPos = {
		.x = (float)SCREEN_WIDTH / 2.0f,
		.y = (float)(SCREEN_HEIGHT + MAP_HEIGHT + 25.0f) / 2.0f
	};

	Vector2 textOutlinePos = {
		.x = textPos.x + 2.0f,
		.y = textPos.y + 2.0f
	};
	
	Vector2 text2Pos = {
		.x = (float)(float)SCREEN_WIDTH / 2.0f,
		.y = (float)(SCREEN_HEIGHT + MAP_HEIGHT + 100.0f) / 2.0f
	};

	Vector2 text2OutlinePos = {
		.x = text2Pos.x + 2.0f,
		.y = text2Pos.y + 2.0f
	};
	
	float deltaTime = (float)(GetTime() - GameVar.TimeSinceStart - GameVar.GameTime);
	float appearingDuration = 2.0f;
	

	Color textColor = Fade(RED, 1.25f * deltaTime * deltaTime / appearingDuration);
	
	Color text2Color = Fade(GRAY, 0.25f * deltaTime * deltaTime / (appearingDuration + 4.0f));


	//printf(CLEAR_IN_LINE "Fade Value: %.3lf\n", (float)(GetTime() / (GameVar.GameTime + 2) ));
	//printf(CLEAR_IN_LINE "Time Value: %.3lf\n", GameVar.GameTime);
	
	DrawTextEx(GameDetailFont, "You Lost!", textOutlinePos, 40.0f, 1.0f, ColorBrightness(textColor, -0.5f));
	DrawTextEx(GameDetailFont, "You Lost!", textPos, 40.0f, 1.0f, textColor);
	
	//DrawTextEx(GameDetailFont, "Press \"R\" to restart", text2OutlinePos, 40.0f, 1.0f, ColorBrightness(text2Color, -0.5f));
	//DrawTextEx(GameDetailFont, "Press \"R\" to restart", text2Pos, 40.0f, 1.0f, text2Color);




}

void DrawWinningText() {

	Vector2 textPos = {
		.x = (float)(float)SCREEN_WIDTH / 2.0f,
		.y = (float)(SCREEN_HEIGHT + MAP_HEIGHT + 25.0f) / 2.0f
	};

	Vector2 textOutlinePos = {
		.x = textPos.x + 2.0f,
		.y = textPos.y + 2.0f
	};

	float deltaTime = (float)(GetTime() - GameVar.TimeSinceStart);
	float appearingDuration = 2.0f;

	float colorLerpFactor = (float)(sin(GetTime() * 3.55) + 0.25);

	if (colorLerpFactor < 0.25f)
		colorLerpFactor = 0.25f;

	if (colorLerpFactor > 0.75f)
		colorLerpFactor = 0.75f;

	Color textColor = Fade(ColorLerp(YELLOW, ORANGE, colorLerpFactor), 1.25f * deltaTime * deltaTime / appearingDuration);

	DrawTextEx(GameDetailFont, "You won!", textOutlinePos, 40.0f, 1.0f, ColorBrightness(textColor, -0.5f));
	DrawTextEx(GameDetailFont, "You won!", textPos, 40.0f, 1.0f, textColor);


	Vector2 text2Pos = {
	.x = (float)(float)SCREEN_WIDTH / 2.0f,
	.y = (float)(SCREEN_HEIGHT + MAP_HEIGHT + 100.0f) / 2.0f
	};

	Vector2 text2OutlinePos = {
		.x = text2Pos.x + 2.0f,
		.y = text2Pos.y + 2.0f
	};

	float appearingDeltaTime = (float)(GetTime() - GameVar.TimeSinceStart - GameVar.GameTime);
	float secondAppearingDuration = 2.0f;

	Color text2Color = Fade(GRAY, 0.25f * appearingDeltaTime * appearingDeltaTime / (secondAppearingDuration + 4.0f));


	//DrawTextEx(GameDetailFont, "Press \"R\" to restart", text2OutlinePos, 40.0f, 1.0f, ColorBrightness(text2Color, -0.5f));
	//DrawTextEx(GameDetailFont, "Press \"R\" to restart", text2Pos, 40.0f, 1.0f, text2Color);


}

void DrawBeginningGuide() {

	Vector2 textPos = {
		.x = (float)(float)SCREEN_WIDTH / 2.0f,
		.y = (float)(SCREEN_HEIGHT + MAP_HEIGHT + 25.0f) / 2.0f
	};

	Vector2 textOutlinePos = {
		.x = textPos.x + 2.0f,
		.y = textPos.y + 2.0f
	};
	
	Vector2 secondTextOutlinePos = {
		.x = textPos.x + 2.0f,
		.y = textPos.y - 2.0f
	};

	float deltaTime = (float)(GetTime() - GameVar.TimeSinceStart);
	float appearingDuration = 2.0f;

	float colorLerpFactor = (float) (sin(GetTime() * 1.55) + 0.5);

	if (colorLerpFactor < 0.25f)
		colorLerpFactor = 0.25f;

	if (colorLerpFactor > 0.75f)
		colorLerpFactor = 0.75f;

	Color textColor = Fade(ColorLerp(SKYBLUE, PINK, colorLerpFactor), 1.25f * deltaTime * deltaTime / appearingDuration);

	DrawTextEx(GameDetailFont, "Click on any tiles to start!", textOutlinePos, 40.0f, 1.0f, ColorBrightness(textColor, -0.5f));
	DrawTextEx(GameDetailFont, "Click on any tiles to start!", secondTextOutlinePos, 40.0f, 1.0f, ColorBrightness(textColor, -0.5f));
	DrawTextEx(GameDetailFont, "Click on any tiles to start!", textPos, 40.0f, 1.0f, textColor);


}

void ShowGameDetails() {

	
	DrawBackgroundBoard();
	
	DrawTimer();
	
	if (GameVar.GameState == GAME_PLAYING && !IsGameStarted()) {

		DrawBeginningGuide();

	}

	if (GameVar.GameState == GAME_LOST)
		DrawLosingText();

	if (GameVar.GameState == GAME_WON)
		DrawWinningText();
}

void ShowGameConfiguration() {

	DrawRectangleLines(0, 0, SCREEN_WIDTH, 51, BLACK);
	DrawRectangle(0, 0, SCREEN_WIDTH, 50, DARKGRAY);

	if (GameVar.MapSize > 9) {
		DrawText(TextFormat("Map Size:    %d", GameVar.MapSize), 12, 12, 30, BLACK);
		DrawText(TextFormat("Map Size:    %d", GameVar.MapSize), 10, 10, 30, WHITE);
	}
	else {
		DrawText(TextFormat("Map Size:    0%d", GameVar.MapSize), 12, 12, 30, BLACK);
		DrawText(TextFormat("Map Size:    0%d", GameVar.MapSize), 10, 10, 30, WHITE);

	}
	//DrawText("Press w/s to increase/decrease map size", MeasureText(TextFormat("Map Size: %d", GameVar.MapSize), 30) + 72, 12, 25, BLACK);
	//DrawText("Press w/s to increase/decrease map size", MeasureText(TextFormat("Map Size: %d", GameVar.MapSize), 30) + 70, 10, 25, WHITE);

}

void DrawPreparingMapTiles() {

	if (GetTime() < GameVar.TimeSinceStart)
		return;

	Vector2 rectPosition;

	Vector2 rectSize;

	double elapsedTime = GetTime() - GameVar.TimeSinceStart;

	float scaleFactor = (float)(2.0f * elapsedTime * elapsedTime) / 1.0f;

	if (scaleFactor > 1.0f)
		scaleFactor = 1.0f;


	rectSize.x = Tiles[0][0].RectProperties.width * scaleFactor;
	rectSize.y = Tiles[0][0].RectProperties.height * scaleFactor;

	Vector2 BelowRectanglePos = {
		.x = (float)SCREEN_WIDTH - MAP_WIDTH,
		.y = (float)SCREEN_HEIGHT - MAP_HEIGHT


	};

	Vector2 BelowRectangleSize = {
		.x = MAP_WIDTH + BELOW_RECTANGLE_SIZE * 2.0f,
		.y = MAP_HEIGHT + BELOW_RECTANGLE_SIZE * 2.0f,


	};

	BelowRectanglePos.x = BelowRectanglePos.x / 2.0f - BELOW_RECTANGLE_SIZE;
	BelowRectanglePos.y = BelowRectanglePos.y / 2.0f - BELOW_RECTANGLE_SIZE;

	DrawRectangleV(BelowRectanglePos, BelowRectangleSize, Fade(PINK, scaleFactor));

	for (int i = 0; i < MapData.row; i++) {

		for (int j = 0; j < MapData.column; j++) {


			rectPosition.x = Tiles[i][j].RectProperties.x + Tiles[0][0].RectProperties.width / 2.0f - rectSize.x / 2.0f;
			rectPosition.y = Tiles[i][j].RectProperties.y + Tiles[0][0].RectProperties.height / 2.0f - rectSize.y / 2.0f;

			float colorLerpFactor = 0.0f;

			Rectangle outlineRect = {
				.x = rectPosition.x - MAP_TILE_OUTLINE_THICKNESS,
				.y = rectPosition.y - MAP_TILE_OUTLINE_THICKNESS,
				.width = rectSize.x + MAP_TILE_OUTLINE_THICKNESS * 2.0f,
				.height = rectSize.y + MAP_TILE_OUTLINE_THICKNESS * 2.0f,

			};

			AdjustColorLerpFactor(&colorLerpFactor, i, j);

			if (rectSize.x > 1.0f) {
				DrawRectangleV(rectPosition, rectSize, ColorLerp(BLACK, GRAY, colorLerpFactor));

				DrawRectangleLinesEx(outlineRect, MAP_TILE_OUTLINE_THICKNESS, MAP_TILE_BORDER_COLOR);
			}
			//if ((ALWAYS_DRAW_BOMB || GameVar.GameState == GAME_LOST) && Tiles[i][j].tileValue == BOMB_TILE)
			//	DrawBomb(Tiles[i][j]);
		}
	}

	if (scaleFactor <= 0.025f) {

		PlaySound(Restart);


	}

	if (scaleFactor == 1.0f) {
		GameVar.GameState = GAME_PLAYING;

	}
}

void DrawClearingMapTiles() {

	Color startColor[] = {
		GRAY,
		GRAY,
		GRAY,
		GRAY,
		MAP_TILE_FLAGGED_HOVERING_COLOR,
		RED
	};

	Color endColor[] = {
		GRAY,
		GRAY,
		MAP_TILE_REVEALED_COLOR,
		MAP_TILE_REVEALED_COLOR,
		RED,
		MAP_TILE_FLAGGED_HOVERING_COLOR
	};

	Vector2 rectPosition;

	Vector2 rectSize;

	double elapsedTime = GetTime() - GameVar.TimeSinceStart;

	float scaleFactor = 1.0f - (float)(0.75f * elapsedTime * elapsedTime) / MAP_TILE_PREPARE_AND_CLEAR_DURATION;

	if (scaleFactor < 0.0f)
		scaleFactor = 0.0f;

	if (scaleFactor > 1.0f)
		scaleFactor = 1.0f;


	rectSize.x = Tiles[0][0].RectProperties.width * scaleFactor;
	rectSize.y = Tiles[0][0].RectProperties.height * scaleFactor;

	Vector2 BelowRectanglePos = {
		.x = (float)SCREEN_WIDTH - MAP_WIDTH,
		.y = (float)SCREEN_HEIGHT - MAP_HEIGHT


	};

	Vector2 BelowRectangleSize = {
		.x = MAP_WIDTH + BELOW_RECTANGLE_SIZE * 2.0f,
		.y = MAP_HEIGHT + BELOW_RECTANGLE_SIZE * 2.0f,


	};

	BelowRectanglePos.x = BelowRectanglePos.x / 2.0f - BELOW_RECTANGLE_SIZE;
	BelowRectanglePos.y = BelowRectanglePos.y / 2.0f - BELOW_RECTANGLE_SIZE;

	DrawRectangleV(BelowRectanglePos, BelowRectangleSize, Fade(PINK, scaleFactor));

	for (int i = 0; i < MapData.row; i++) {

		for (int j = 0; j < MapData.column; j++) {


			rectPosition.x = Tiles[i][j].RectProperties.x + Tiles[0][0].RectProperties.width / 2.0f - rectSize.x / 2.0f;
			rectPosition.y = Tiles[i][j].RectProperties.y + Tiles[0][0].RectProperties.height / 2.0f - rectSize.y / 2.0f;


			//rectPosition.x = rectPosition.x - rectSize.x / 2.0f;
			//rectPosition.y = rectPosition.y / (scaleFactor * scaleFactor) + (1.0f - scaleFactor * scaleFactor) * rectSize.x * 0.05f * rectSize.x;

			float colorLerpFactor = 0.0f;

			Rectangle outlineRect = {
				.x = rectPosition.x - MAP_TILE_OUTLINE_THICKNESS,
				.y = rectPosition.y - MAP_TILE_OUTLINE_THICKNESS,
				.width = rectSize.x + MAP_TILE_OUTLINE_THICKNESS * 2.0f,
				.height = rectSize.y + MAP_TILE_OUTLINE_THICKNESS * 2.0f,

			};

			AdjustColorLerpFactor(&colorLerpFactor, i, j);

			if (rectSize.x > 1.0f) {
				DrawRectangleV(rectPosition, rectSize, ColorLerp(startColor[Tiles[i][j].tileState], endColor[Tiles[i][j].tileState], colorLerpFactor));


				DrawRectangleLinesEx(outlineRect, MAP_TILE_OUTLINE_THICKNESS, MAP_TILE_BORDER_COLOR);
			}
			//if ((ALWAYS_DRAW_BOMB || GameVar.GameState == GAME_LOST) && Tiles[i][j].tileValue == BOMB_TILE)
			//	DrawBomb(Tiles[i][j]);
		}
	}
	if (scaleFactor == 0.0f) {
	//	GameVar.TimeSinceStart = GetTime();
		GameVar.GameState = GAME_PREPARING;


		SetupNewGame();
	//	PlaySound(Restart);

	}
}

void GetButtonsInCurrentState(int* indexOfButtons, int* buttonNumber) {

	switch (GameVar.GameState) {

	case MENU:
		Buttons[START_GAME].buttonVisibility = 1;

		ChangeButtonPosition(&Buttons[START_GAME], Vector2{0.0f, (float)SCREEN_HEIGHT / 2.0f});
		ChangeButtonPosition(&Buttons[BACK_TO_MENU], Vector2{ (float)(SCREEN_WIDTH)-75.0f, (float)(SCREEN_HEIGHT + MAP_HEIGHT + 110.0f) / 2.0f });

		indexOfButtons[0] = START_GAME;
		indexOfButtons[1] = BACK_TO_MENU;
		*buttonNumber = 2;
		break;

	case MENU_CLEARING:

		Buttons[START_GAME].buttonVisibility = 0;

		ChangeButtonPosition(&Buttons[START_GAME], Vector2{ 0.0f, (float)SCREEN_HEIGHT / 2.0f });

		indexOfButtons[0] = START_GAME;

		break;

	case GAME_PLAYING:
		Buttons[BACK_TO_MENU].buttonVisibility = 1;

		ChangeButtonPosition(&Buttons[ENABLE_FLAG_MODE], Vector2{ 20.0f, (float)(SCREEN_HEIGHT + MAP_HEIGHT + 110.0f) / 2.0f });
		ChangeButtonPosition(&Buttons[DISABLE_FLAG_MODE], Vector2{ 20.0f, (float)(SCREEN_HEIGHT + MAP_HEIGHT + 110.0f) / 2.0f });
		ChangeButtonPosition(&Buttons[BACK_TO_MENU], Vector2{ (float)(SCREEN_WIDTH) - 75.0f, (float)(SCREEN_HEIGHT + MAP_HEIGHT + 110.0f) / 2.0f});
		indexOfButtons[0] = ENABLE_FLAG_MODE;
		indexOfButtons[1] = DISABLE_FLAG_MODE;
		indexOfButtons[2] = START_GAME;
		indexOfButtons[3] = BACK_TO_MENU;
		*buttonNumber = 4;
		break;

	case GAME_PREPARING:
		indexOfButtons[0] = START_GAME;
		*buttonNumber = 1;
		break;

	case GAME_CLEARING:
		ChangeButtonPosition(&Buttons[RESTART_GAME], Vector2{ 400.0f, (float)(SCREEN_HEIGHT + MAP_HEIGHT + 110.0f) / 2.0f });
		indexOfButtons[0] = RESTART_GAME;
		*buttonNumber = 1;
		break;

	default:
		// GAME_WON AND GAME_LOST
		Buttons[RESTART_GAME].buttonVisibility = 1;
		Buttons[BACK_TO_MENU].buttonVisibility = 1;

		ChangeButtonPosition(&Buttons[INCREASE_MAP_SIZE], Vector2{ 240.0f, 10.0f });
		ChangeButtonPosition(&Buttons[DECREASE_MAP_SIZE], Vector2{ 160.0f, 10.0f });
		ChangeButtonPosition(&Buttons[RESTART_GAME], Vector2{ 400.0f, (float)(SCREEN_HEIGHT + MAP_HEIGHT + 110.0f) / 2.0f });
		indexOfButtons[0] = DECREASE_MAP_SIZE;
		indexOfButtons[1] = INCREASE_MAP_SIZE;
		indexOfButtons[2] = RESTART_GAME;
		indexOfButtons[3] = BACK_TO_MENU;
		*buttonNumber = 4;
		break;

	}



}

void DrawTextVisualization(Rectangle currentRect ,const char* text ,float textSize, Font currentFont) {

	Vector2 size = MeasureTextEx(currentFont, text, textSize, 1.0f);

	Vector2 position = {
		.x = currentRect.x + currentRect.width / 2.0f - size.x / 2.0f,
		.y = currentRect.y + currentRect.height / 2.0f - size.y / 2.0f
	};



	DrawRectangleV(position, size, RED);



}

void DrawButtons() {
	
	int indexOfButtons[NUMBER_OF_BUTTONS] = { 0 };
	int buttonNumber = 0;

	GetButtonsInCurrentState(indexOfButtons, &buttonNumber);


	for (int i = 0; i < buttonNumber; i++) {

		int buttonIndex = indexOfButtons[i];
		
		Rectangle outlineRect = {
			.x = Buttons[buttonIndex].mainButton.x - BUTTON_OUTLINE_THICKNESS,
			.y = Buttons[buttonIndex].mainButton.y - BUTTON_OUTLINE_THICKNESS,
			.width = Buttons[buttonIndex].mainButton.width + BUTTON_OUTLINE_THICKNESS * 2.0f,
			.height = Buttons[buttonIndex].mainButton.height + BUTTON_OUTLINE_THICKNESS * 2.0f,

		};

		float colorBrightnessFactor = 0.0f;
		float textScaleOffset = 0.95f;
		if (Buttons[buttonIndex].buttonState == IS_HOVERING) {
			colorBrightnessFactor = 0.6f;
			textScaleOffset -= (float)fabs( sin(GetTime()) ) * (float)fabs( cos(GetTime()) ) * 0.15f;
			
		}

		float textSize = CalculateTextSize(Buttons[buttonIndex], textScaleOffset);

		Vector2 textLenVec = MeasureTextEx(GameDetailFont, Buttons[buttonIndex].buttonContent, textSize, 1.0f);
		
		Vector2 textPos = {
			.x = Buttons[buttonIndex].mainButton.x + Buttons[buttonIndex].mainButton.width / 2.0f - textLenVec.x / 2.0f,
			.y = Buttons[buttonIndex].mainButton.y + Buttons[buttonIndex].mainButton.height / 2.0f - textLenVec.y / 2.0f
		};

		
		
		Color buttonColor = ColorBrightness(Buttons[buttonIndex].buttonColor, colorBrightnessFactor);
		float colorLerpFactor = (float)(GetTime() + 0.01 - Buttons[buttonIndex].timeSinceClick) / (BUTTON_COLOR_TRANSITION_TIME);
		Color LerpColor = ColorBrightness(buttonColor, -0.6f);
		
		LerpColor = ColorLerp(LerpColor, buttonColor, colorLerpFactor);

		float alpha = (float)(GetTime() - Buttons[buttonIndex].timeSinceAppear) / (BUTTON_DIS_APPEAR_TRANSITION_TIME);
		
		if (!Buttons[buttonIndex].buttonVisibility) {
			//printf("%s Visibility: %f\n", Buttons[buttonIndex].buttonContent, alpha);
			alpha =  1.0f - (float)(GetTime() - Buttons[buttonIndex].timeSinceClick) / (BUTTON_DIS_APPEAR_TRANSITION_TIME - 0.25f);

		}

		LerpColor = Fade(LerpColor, alpha);

		//printf("Alpha: %f\n", alpha);
		//if(buttonIndex == RESTART_GAME)
		//	printf("%s Text Size: %f\n\n", Buttons[RESTART_GAME].buttonContent, textSize);


		DrawRectangleRec(outlineRect, Fade(BLACK, alpha - 0.59f));

		DrawRectangleRec(Buttons[buttonIndex].mainButton, LerpColor);

		//DrawTextVisualization(Buttons[buttonIndex].mainButton, Buttons[buttonIndex].buttonContent, textSize, GameDetailFont);

		DrawTextEx(GameDetailFont, Buttons[buttonIndex].buttonContent, textPos, textSize, 1.0f, Fade(BLACK, alpha));

	}

}

void DrawMenuForFun() {

	

	Vector2 rectSize = {
		.x = 300.0f,
		.y = (float)SCREEN_HEIGHT * (float)(GetTime() - GameVar.TimeSinceStart) / 1.5f
	};
	
	
	float elapsedTime = (float)(GetTime() - GameVar.TimeSinceStart + 1);

	Vector2 outlineRectSize = {
		.x = 2.0f,
		.y = (float) SCREEN_HEIGHT

	};
	
	if (GameVar.GameState == MENU)
		elapsedTime -= 0.75f;
	
	if (GameVar.GameState == GAME_PREPARING)
		elapsedTime += 0.35f;

	float outlineAlpha = Clamp(elapsedTime / 0.75f, 0.0f, 1.0f);
	float textAlpha = Clamp((elapsedTime - 0.35f) / 1.5f, 0.0f, 1.0f);

	if (GameVar.GameState == GAME_PREPARING) {

		rectSize.y = (float)SCREEN_HEIGHT - (float)(SCREEN_HEIGHT * elapsedTime / 0.5f);
		outlineAlpha = 1.0f - outlineAlpha;
		textAlpha = 1.0f - (float)sqrt(textAlpha) * 3.0f;
	}

	if (rectSize.y > (float)SCREEN_HEIGHT)
		rectSize.y = (float)SCREEN_HEIGHT;

	Vector2 textPos = {
		.x = 10.0f,
		.y = 10.0f
	};

	
	DrawRectangleV(Vector2{ 300.0f, 0.0f}, outlineRectSize, Fade(BLACK, outlineAlpha));
	DrawRectangleV(Vector2{0.0f, 0.0f,}, rectSize, Fade(DARKBLUE, 0.6f));
	DrawTextEx(GameDetailFont, "Minesweeper\nOn Raylib", Vector2AddValue(textPos, 2.0f), 50.0f, 1.0f, Fade(BLACK, textAlpha));
	DrawTextEx(GameDetailFont, "Minesweeper\nOn Raylib", textPos, 50.0f, 1.0f, Fade(DARKBLUE, textAlpha));
	
	
	

}

void DrawScene() {

	BeginDrawing();


	ClearBackground(RAYWHITE);
	
	switch (GameVar.GameState) {

	case MENU:
		DrawMenuForFun();
		DrawBackgroundBoard();
		break;

	case GAME_PREPARING:
		DrawMenuForFun();
		DrawBackgroundBoard();
		DrawPreparingMapTiles();
		break;

	case GAME_CLEARING:
		DrawBackgroundBoard();
		DrawClearingMapTiles();
		break;


	default:
		// GAME_WON AND GAME_LOST
		DrawMapTiles();

		DrawMapTileEffects();
		
		ShowGameDetails();

		break;

	
	}
	//ShowDebug();
	
	
	if (IsRestartPossible())
		ShowGameConfiguration();

	DrawButtons();


	DrawMouse();


	EndDrawing();

}

//int IsTileClickCooldownExpired(Tile currentTile) {
//
//	if (GetTime() - currentTile.timeSinceClick > CLICK_COOLDOWN) return 1;
//
//	return 0;
//}


void ShuffleArray(int* array) {

	int randomIndex, temp;

	for (int i = 0; i < MapData.column; i++) {
		randomIndex = GetRandomValue(0, MapData.column - 1);

		temp = array[randomIndex];
		array[randomIndex] = array[i];
		array[i] = temp;

	}

}

void GenerateBombTiles(int chosenY, int chosenX) {

	int bombsInThisRow;

	int Columns[MAX_MAP_COLUMN];

	for (int i = 0; i < MAX_MAP_COLUMN; i++)
		Columns[i] = i;

	
	//printf("Columns: ");
	
	//for (int i = 0; i < MAX_MAP_COLUMN; i++)
	//	printf("%d ", Columns[i]);
	//
	//printf("\n");


	for (int i = 0; i < MapData.row; i++) {
		//bombsInThisRow = GetRandomValue(0, 2);
		bombsInThisRow = GetRandomValue(0, MapData.column / 2 + GetRandomValue(-1,1));

		if (bombsInThisRow < 0)
			bombsInThisRow = 0;

		//printf(GREEN_TEXT_COLOR "bomb in row %d: %d bombs\n" DEFAULT_TEXT_COLOR, i, bombsInThisRow);
		//MapData.numberOfBombs += bombsInThisRow;

		ShuffleArray(Columns);

		for (int j = 0; j < bombsInThisRow; j++) {

			int randomColumn = Columns[j];

			if (i >= chosenY - 1 && i <= chosenY + 1 && randomColumn >= chosenX - 1 && randomColumn <= chosenX + 1) {
				continue;
			}
			MapData.numberOfBombs++;
			//printf("row: %d | random row: %d\n", i, randomColumn);

			Tiles[i][randomColumn].tileValue = BOMB_TILE;

		}
	}

}

int IsOutOfMapBound(int y, int x) {

	//printf("IsOutOfMapBound: %d\n", (y < 0 || y >= MAX_MAP_ROW) || (x < 0 || x >= MAX_MAP_COLUMN));
	
	return (y < 0 || y >= MapData.row) || (x < 0 || x >= MapData.column);

}

int CheckForSurroundingBombs(int y, int x) {
	
	int currentRow, currentColumn;
	int bombs = 0;
	for (int i = 0; i < 3; i++) {

		currentRow = y + i - 1;

		for (int j = 0; j < 3; j++) {

			currentColumn = x + j - 1;

			//printf(CLEAR_IN_LINE "Check Row : %d and Column : %d\n", currentRow, currentColumn);

			if (!IsOutOfMapBound(currentRow, currentColumn) && Tiles[currentRow][currentColumn].tileValue == BOMB_TILE) {
				//printf("This is a tile bomb\n");
				bombs++;
			}
		}
		//printf("\n");
	}

	//printf(CLEAR_IN_LINE "Number Of Bombs: %d\n", bombs);

	return bombs;
}


void RevealAllBombs(int firstY, int firstX) {

	Tiles[firstY][firstX].timeSinceClick = GetTime() + 0.1;
	Tiles[firstY][firstX].tileState = IS_CLICKED;

	for (int i = 0; i < MapData.row; i++) {

		for (int j = 0; j < MapData.column; j++) {

			if (i == firstY && j == firstX)
				continue;

			if (Tiles[i][j].tileValue != BOMB_TILE)
				continue;

			Tiles[i][j].timeSinceClick = GetTime() + 0.1 + i * 0.475 + j * 0.25;
			Tiles[i][j].tileState = IS_CLICKED;

		}

	}



}

float GetRandomPitch() {
	float randomPitch[] = {
		0.7f,
		0.75f,
		0.8f,
		0.85f,
		0.9f,
		0.95f,
		1.0f,
		1.05f,
		1.1f,
		1.15f,
		1.2f
	};

	
	return randomPitch[GetRandomValue(0, 10)];
}

void RevealTiles(int y, int x) {
	//static double lastTime = GetTime();
	//static double times = 0;
	if (IsOutOfMapBound(y, x) || Tiles[y][x].tileState == IS_CLICKED){
		return;
	}

	if (Tiles[y][x].tileValue == BOMB_TILE) {
		GameVar.GameState = GAME_LOST;
		RevealAllBombs(y, x);

		PlaySound(Explosion);
		return;

	}

	int bombs = CheckForSurroundingBombs(y, x);

	MapData.correctRevealedTiles++;

	if (bombs) {

		Tiles[y][x].tileValue = bombs;
		Tiles[y][x].timeSinceClick = GetTime() + 0.1;
		Tiles[y][x].tileState = IS_CLICKED;
		SetSoundPitch(Reveal, GetRandomPitch());
		
		PlaySound(Reveal);
		//times++;
		//while (GetTime() - lastTime < 1.5)
		return;
		

	}
	
	Tiles[y][x].timeSinceClick = GetTime() + 0.1;
	Tiles[y][x].tileState = IS_CLICKED;

	PlaySound(Reveal);

	// Vertial and Horizonal Tiles
	RevealTiles(y - 1, x);
	RevealTiles(y + 1, x);
	RevealTiles(y, x + 1);
	RevealTiles(y, x - 1);


	//Diagonal Tiles
	RevealTiles(y - 1, x - 1);
	RevealTiles(y - 1, x + 1);
	RevealTiles(y + 1, x + 1);
	RevealTiles(y + 1, x - 1);

}


void CheckTileStates() {

	if (GameVar.GameState != GAME_PLAYING)
		return;

	if (IsWon()) {
		GameVar.GameState = GAME_WON;
		return;
	}
	Vector2 mousePosition = GetMousePosition();

	for (int i = 0; i < MapData.row; i++) {

		for (int j = 0; j < MapData.column; j++) {


			if (CheckCollisionPointRec(mousePosition, Tiles[i][j].RectProperties)) {
				
				if (Tiles[i][j].timeSinceHovering == 0)
					Tiles[i][j].timeSinceHovering = GetTime();

				// For hovering animation
				if (Tiles[i][j].tileState == NONE) {
					Tiles[i][j].tileState = IS_HOVERING;

				}

				
				if (Tiles[i][j].tileState == IS_CLICKED) {
					Tiles[i][j].tileState = IS_CLICKED_AND_HOVERING;

				}

				if (Tiles[i][j].tileState == IS_FLAGGED) {
					Tiles[i][j].tileState = IS_FLAGGED_AND_HOVERING;

				}


				if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && (Tiles[i][j].tileState == IS_HOVERING || Tiles[i][j].tileState == IS_FLAGGED_AND_HOVERING)) {


					if (!GameVar.FlagMode) {

						if (Tiles[i][j].tileState == IS_FLAGGED_AND_HOVERING)
							continue;

						if (!IsGameStarted()) {
							GameVar.TimeSinceStart = GetTime();
							GenerateBombTiles(i, j);
						}


						RevealTiles(i, j);

						//Tiles[i][j].tileState = IS_CLICKED;
						//Tiles[i][j].timeSinceClick = GetTime();
					}
					else {

						if (Tiles[i][j].tileState == IS_HOVERING) {
							PlaySound(PlaceFlag);
							SetSoundPitch(PlaceFlag, GetRandomPitch());
							Tiles[i][j].tileState = IS_FLAGGED;
							Tiles[i][j].timeSinceClick = GetTime();
						}

						if (Tiles[i][j].tileState == IS_FLAGGED_AND_HOVERING) {
							PlaySound(PickFlag);
							SetSoundPitch(PickFlag, GetRandomPitch());
							Tiles[i][j].tileState = NONE;
							Tiles[i][j].timeSinceClick = GetTime();

						}


					}
				}


				if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
					
					if (Tiles[i][j].tileState == IS_HOVERING) {
						PlaySound(PlaceFlag);
						SetSoundPitch(PlaceFlag, GetRandomPitch());
						Tiles[i][j].tileState = IS_FLAGGED;
						Tiles[i][j].timeSinceClick = GetTime();
					}
					
					if (Tiles[i][j].tileState == IS_FLAGGED_AND_HOVERING) {
						PlaySound(PickFlag);
						SetSoundPitch(PickFlag, GetRandomPitch());
						Tiles[i][j].tileState = NONE;
						Tiles[i][j].timeSinceClick = GetTime();

					}
				}

			}else {
				
				
				// For leaving animation
				if (Tiles[i][j].tileState == IS_HOVERING || Tiles[i][j].tileState == IS_FLAGGED_AND_HOVERING)
					Tiles[i][j].timeSinceHovering = GetTime();
				

				if(Tiles[i][j].tileState == IS_HOVERING)
					Tiles[i][j].tileState = NONE;

				if (Tiles[i][j].tileState == IS_CLICKED_AND_HOVERING)
					Tiles[i][j].tileState = IS_CLICKED;
				
				if (Tiles[i][j].tileState == IS_FLAGGED_AND_HOVERING)
					Tiles[i][j].tileState = IS_FLAGGED;
				//Tiles[i][j].timeSinceClick = 0.0f;



				//Tiles[i][j].timeSinceHovering = 0;
			}
		}

	}


}


void ProcessButtonUtility(Button *currentButton, double* timeSincePress) {
	if (GetTime() - (*timeSincePress) < 0.265)
		return;
	*timeSincePress = GetTime();

	switch (currentButton->buttonUtility) {

	case CHANGE_VALUE:

		ChangeValue(currentButton);
		
		break;

	case CHANGE_GAME_STATE:
		ChangeGameState(currentButton);
		break;
	}


}

void CheckButtons(double* timeSincePress) {
	int indexOfButtons[NUMBER_OF_BUTTONS] = { 0 };
	int buttonNumber = 0;
	Vector2 mousePosition = GetMousePosition();

	GetButtonsInCurrentState(indexOfButtons, &buttonNumber);

	for (int i = 0; i < buttonNumber; i++) {

		int buttonIndex = indexOfButtons[i];

		if (!Buttons[buttonIndex].buttonVisibility)
			continue;

		if (CheckCollisionPointRec(mousePosition, Buttons[buttonIndex].mainButton)) {

			Buttons[buttonIndex].buttonState = IS_HOVERING;


		}
		else {
			Buttons[buttonIndex].buttonState = NONE;
			continue;
		}
		if (Buttons[buttonIndex].buttonState == IS_HOVERING && IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {


			Buttons[buttonIndex].buttonState = IS_CLICKED;
			Buttons[buttonIndex].timeSinceClick = GetTime();


		}

		if (Buttons[buttonIndex].buttonState == IS_CLICKED) {
			
			ProcessButtonUtility(&Buttons[buttonIndex], timeSincePress);

		}


	}



}


void CheckAndLoadMouseTextures() {


	MouseTextures[MOUSE_IDLE_TEXTURE] = LoadTexture("./Texture/Mouse/Mouse_Idle.png");

	if (IsTextureValid(MouseTextures[MOUSE_IDLE_TEXTURE])) printf(GREEN_TEXT_COLOR BOLD_ON "Mouse Idle Texture loaded!\n" DEFAULT_TEXT_COLOR BOLD_OFF);
	else printf( RED_TEXT_COLOR BOLD_ON "Mouse Idle Texture wasn't loaded!\n"  DEFAULT_TEXT_COLOR BOLD_OFF);


	MouseTextures[MOUSE_LEFT_CLICK_TEXTURE] = LoadTexture("./Texture/Mouse/Mouse_Left_Click.png");

	if (IsTextureValid(MouseTextures[MOUSE_LEFT_CLICK_TEXTURE])) printf(GREEN_TEXT_COLOR BOLD_ON "Mouse Left Click Texture loaded!\n" DEFAULT_TEXT_COLOR BOLD_OFF);
	else printf(RED_TEXT_COLOR BOLD_ON "Mouse Left Click Texture wasn't loaded!\n"  DEFAULT_TEXT_COLOR BOLD_OFF);
	
	MouseTextures[MOUSE_RIGHT_CLICK_TEXTURE] = LoadTexture("./Texture/Mouse/Mouse_Right_Click.png");

	if (IsTextureValid(MouseTextures[MOUSE_RIGHT_CLICK_TEXTURE])) printf(GREEN_TEXT_COLOR BOLD_ON "Mouse Right Click Texture loaded!\n" DEFAULT_TEXT_COLOR BOLD_OFF);
	else printf(RED_TEXT_COLOR BOLD_ON "Mouse Right Click Texture wasn't loaded!\n"  DEFAULT_TEXT_COLOR BOLD_OFF);


}

void CheckAndLoadSounds() {
	InitAudioDevice();
	
	Sound *AllSounds[] = {
		&Explosion,
		&Reveal,
		&Restart,
		&Clear,
		&ChangeSetting,
		&DenyChangingSetting,
		&RestartButton,
		&Disappear,
		&EnableFlag,
		&DisableFlag,
		&PlaceFlag,
		&PickFlag,
		&GeneralChooseButton,

	};

	const char *soundNames[] = {
		"Explosion",
		"Reveal",
		"Restart",
		"Clear",
		"Change Setting",
		"Deny Changing Setting",
		"Restart Button",
		"Disappear",
		"Enable Flag",
		"Disable Flag",
		"Place Flag",
		"Pick Flag",
		"General Choosing Button",

	};

	const char *soundPaths[] = {
		"./Sounds/explosion.mp3",
		"./Sounds/reveal.mp3",
		"./Sounds/restart.mp3",
		"./Sounds/clear.mp3",
		"./Sounds/setting_change.mp3",
		"./Sounds/setting_change_deny.mp3",
		"./Sounds/restart_button.mp3",
		"./Sounds/disappear.mp3",
		"./Sounds/flag_enable.mp3",
		"./Sounds/flag_disable.mp3",
		"./Sounds/flag_place.mp3",
		"./Sounds/flag_pick.mp3",
		"./Sounds/general_choose_button.mp3",

	};

	float soundVolumes[] = {

		1.5f,
		1.95f,
		0.7f,
		0.7f,
		0.5f,
		1.0f,
		0.7f,
		0.7f,
		0.3f,
		0.1f,
		0.5f,
		1.95f,
		1.0f,

	};

	int numberOfSounds = sizeof(soundNames) / sizeof(const char*);

	for (int i = 0; i < numberOfSounds; i++) {

		*(AllSounds[i]) = LoadSound(soundPaths[i]);
		if (IsSoundValid(*AllSounds[i]))
			printf(GREEN_TEXT_COLOR BOLD_ON "%s sound loaded successfully!\n" DEFAULT_TEXT_COLOR BOLD_OFF, soundNames[i]);
		else printf(RED_TEXT_COLOR BOLD_ON "%s sound sound failed to load!\n" DEFAULT_TEXT_COLOR BOLD_OFF, soundNames[i]);

		//printf("%s : %f\n", soundNames[i], soundVolumes[i]);
		SetSoundVolume(*(AllSounds[i]), soundVolumes[i]);

	}


	SetSoundPitch(Restart, 0.8f);
	
	SetSoundPitch(RestartButton, 0.875f);

	SetSoundPitch(Disappear, 0.7f);

	SetSoundPitch(EnableFlag, 0.85f);
	//SetSoundPitch(DisableFlag, 0.7f);

	//SetSoundPitch(PlaceFlag, 0.85f);

	const char* musicPaths[] = {
		"./Sounds/HOME_DX7II.mp3",
		"./Sounds/HelloMeteor_AtLastLight.mp3",
		"./Sounds/HelloMeteor_RushingGreen.mp3",
		"./Sounds/HOME_BeforeTheNight.mp3",
	};

	float musicVolumes[] = {

		0.75f,
		1.45f,
		0.6f,
		0.35f

	};

	int numberOfMusic = sizeof(BackgroundMusicNames) / sizeof(char*);

	for (int i = 0; i < numberOfMusic; i++) {

		BackgroundMusic[i] = LoadMusicStream(musicPaths[i]);
		if (IsMusicValid(BackgroundMusic[i]))
			printf(GREEN_TEXT_COLOR BOLD_ON "%s sound loaded successfully!\n" DEFAULT_TEXT_COLOR BOLD_OFF, BackgroundMusicNames[i]);
		else printf(RED_TEXT_COLOR BOLD_ON "%s sound sound failed to load!\n" DEFAULT_TEXT_COLOR BOLD_OFF, BackgroundMusicNames[i]);


		SetMusicVolume(BackgroundMusic[i], musicVolumes[i]);

	}

}

void UnloadAllSounds() {

	UnloadSound(Explosion);
	UnloadSound(Reveal);
	UnloadSound(Restart);
	UnloadSound(ChangeSetting);
	UnloadSound(DenyChangingSetting);
	UnloadSound(RestartButton);
	UnloadSound(Disappear);
	UnloadSound(EnableFlag);
	UnloadSound(DisableFlag);
	UnloadSound(PlaceFlag);
	UnloadSound(PickFlag);
	UnloadSound(GeneralChooseButton);

	UnloadMusicStream(BackgroundMusic[0]);
	UnloadMusicStream(BackgroundMusic[1]);
	UnloadMusicStream(BackgroundMusic[2]);
	UnloadMusicStream(BackgroundMusic[3]);
	
}

void UnloadAllTextures() {

	UnloadTexture(MouseTextures[0]);
	UnloadTexture(MouseTextures[1]);
	UnloadTexture(MouseTextures[2]);

}

void CheckAndLoadFonts() {

	NumberOfBombsOnTileFont = LoadFontEx("./Texture/Fonts/coolvetica/Coolvetica_Rg.otf",100, NULL, 0);
	GenTextureMipmaps(&NumberOfBombsOnTileFont.texture);
	SetTextureFilter(NumberOfBombsOnTileFont.texture, TEXTURE_FILTER_TRILINEAR);
	if (IsFontValid(NumberOfBombsOnTileFont))
		printf(GREEN_TEXT_COLOR BOLD_ON"Number Of Bombs On Tile Font loaded successfully!\n" BOLD_OFF DEFAULT_TEXT_COLOR);
	else
		printf(RED_TEXT_COLOR BOLD_ON "Number Of Bombs On Tile Font failed to load!\n" BOLD_OFF DEFAULT_TEXT_COLOR);
	

	GameDetailFont = LoadFontEx("./Texture/Fonts/bebas/Bebas-Regular.otf",100, NULL, 0);
	GenTextureMipmaps(&GameDetailFont.texture);
	SetTextureFilter(GameDetailFont.texture, TEXTURE_FILTER_TRILINEAR);
	if (IsFontValid(GameDetailFont))
		printf(GREEN_TEXT_COLOR BOLD_ON"Game Detail Font loaded successfully!\n" BOLD_OFF DEFAULT_TEXT_COLOR);
	else
		printf(RED_TEXT_COLOR BOLD_ON "Game Detail Font failed to load!\n" BOLD_OFF DEFAULT_TEXT_COLOR);

}


void UnloadAllFonts() {

	UnloadFont(NumberOfBombsOnTileFont);
	UnloadFont(GameDetailFont);
}

void TextScalingKeysCheck() {
	float increaseScale = 1.0f;
	if (IsKeyDown(KEY_PERIOD)) {

		for (int i = 0; i < NUMBER_OF_BUTTONS; i++) {

			Buttons[i].mainButton.width += increaseScale;
		}

	}

	if (IsKeyDown(KEY_COMMA)) {

		for (int i = 0; i < NUMBER_OF_BUTTONS; i++) {

			Buttons[i].mainButton.width -= increaseScale;

		}
	}

	if (IsKeyDown(KEY_PERIOD) && IsKeyDown(KEY_LEFT_SHIFT)) {

		for (int i = 0; i < NUMBER_OF_BUTTONS; i++) {

			Buttons[i].mainButton.height += increaseScale;
		}

	}

	if (IsKeyDown(KEY_COMMA) && IsKeyDown(KEY_LEFT_SHIFT)) {

		for (int i = 0; i < NUMBER_OF_BUTTONS; i++) {

			Buttons[i].mainButton.height -= increaseScale;

		}
	}


}

void TemporaryKeysCheck(double *timeSincePress) {

	TextScalingKeysCheck();

	if (IsKeyPressed(KEY_R) && IsRestartPossible()) {
		ProcessButtonUtility(&Buttons[RESTART_GAME], timeSincePress);

	}

	if (IsKeyDown(KEY_D) && IsRestartPossible()) {

		ProcessButtonUtility(&Buttons[INCREASE_MAP_SIZE], timeSincePress);

	}

	if (IsKeyDown(KEY_A) && IsRestartPossible()) {

		ProcessButtonUtility(&Buttons[DECREASE_MAP_SIZE], timeSincePress);
	}
	
	if (GetTime() - (*timeSincePress) < 0.265)
		return;
	
	if (IsKeyPressed(KEY_M)) {

		*timeSincePress = GetTime();

		if (GameVar.PlayBackgroundMusic)
			GameVar.PlayBackgroundMusic = 0;
		else
			GameVar.PlayBackgroundMusic = 1;
	
	}
	

	
	if (IsKeyPressed(KEY_SPACE)) {
		*timeSincePress = GetTime();

		if (GameVar.FlagMode) {

			ProcessButtonUtility(&Buttons[DISABLE_FLAG_MODE], timeSincePress);

		}
		else {

			ProcessButtonUtility(&Buttons[ENABLE_FLAG_MODE], timeSincePress);

		}

	}


}


void CheckMusicStream(int musicIndexList[NUMBER_OF_MUSIC]) {
	static int currentIndex = 0;
	GameVar.BackgroundMusicIndex = musicIndexList[currentIndex];

	if (IsMusicEnded() || IsKeyPressed(KEY_P)) {

		StopMusicStream(BackgroundMusic[GameVar.BackgroundMusicIndex]);

		currentIndex++;

		if (currentIndex > NUMBER_OF_MUSIC - 1)
			currentIndex = 0;
		GameVar.BackgroundMusicIndex = musicIndexList[currentIndex];

		printf(CLEAR_IN_LINE BOLD_ON YELLOW_TEXT_COLOR "Current playing: %s\n" DEFAULT_TEXT_COLOR BOLD_OFF, BackgroundMusicNames[GameVar.BackgroundMusicIndex]);
	}

	

	if (!IsMusicStreamPlaying(BackgroundMusic[GameVar.BackgroundMusicIndex]))
		PlayMusicStream(BackgroundMusic[GameVar.BackgroundMusicIndex]);



	UpdateMusicStream(BackgroundMusic[GameVar.BackgroundMusicIndex]);

}

void PrintDebug() {


	//printf(CLEAR_IN_LINE "Tiles[0][0] Hovering time: %lf\n", Tiles[0][0].timeSinceHovering);
	//printf(CLEAR_IN_LINE "Tiles[0][0] tileState: %s\n", tileStateText[Tiles[0][0].tileState]);
	//printf(CLEAR_IN_LINE "Tiles[0][0] Click time: %lf\n", Tiles[0][0].timeSinceClick);
	//printf(CLEAR_IN_LINE "Revealed Tiles: %d\n", MapData.correctRevealedTiles);

	//printf(CLEAR_IN_LINE "Game State: %s\n", GameStateText[GameVar.GameState]);
	printf(CLEAR_IN_LINE "Correct Revealed Tiles: %d\n", MapData.correctRevealedTiles);
	printf(CLEAR_IN_LINE "Number Of Bombs: %d\n", MapData.numberOfBombs);
	printf(CLEAR_UNTIL_END RESET_CURSOR_POSITION);


}

void UnloadResources() {

	UnloadAllTextures();

	UnloadAllSounds();

	UnloadAllFonts();

}


int IsValidMapSize() {


	if (MapData.column > MAX_MAP_COLUMN || MapData.column < 1) {

		printf(RED_TEXT_COLOR BOLD_ON "Invalid Columns ( MAX: %d )\n" DEFAULT_TEXT_COLOR BOLD_OFF, MAX_MAP_COLUMN);
		return 0;
	}

	if (MapData.row > MAX_MAP_ROW || MapData.row < 1) {

		printf(RED_TEXT_COLOR BOLD_ON "Invalid Rows ( MAX: %d )\n" DEFAULT_TEXT_COLOR BOLD_OFF, MAX_MAP_ROW);
		return 0;
	}

	return 1;

}

void GenerateRandomMusicList(int* musicList) {

	for (int i = 0; i < NUMBER_OF_MUSIC; i++) {

		int randomIndex = GetRandomValue(0, 3);
		//printf("Random Index: %d\n", randomIndex);
		int temp = musicList[i];
		musicList[i] = musicList[randomIndex];
		musicList[randomIndex] = temp;
	}

	printf(BOLD_ON "Music List:\n" BOLD_OFF);
	for (int i = 0; i < NUMBER_OF_MUSIC; i++) {

		printf("%s\n", BackgroundMusicNames[musicList[i]]);

	}

}

int main() {
	
	GameVar.MapSize = 6;
	MapData.column = GameVar.MapSize;
	MapData.row = GameVar.MapSize;

	MapData.level = 1;
	


	if (!IsValidMapSize())
		return 1;

	GameVar.GameState = MENU;

	//SetupNewGame();

	//GameVar.GameState = GAME_PREPARING;

	SetTargetFPS(60);

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Window");

	SetRandomSeed((unsigned int)time(NULL));

	int musicList[4] = { 0,1,2,3 };
	GameVar.PlayBackgroundMusic = 1;
	GameVar.BackgroundMusicIndex = 0;
	GenerateRandomMusicList(musicList);
	printf(CLEAR_IN_LINE BOLD_ON YELLOW_TEXT_COLOR "Current playing: %s\n" DEFAULT_TEXT_COLOR BOLD_OFF, BackgroundMusicNames[GameVar.BackgroundMusicIndex]);



	CheckAndLoadMouseTextures();
	CheckAndLoadSounds();
	CheckAndLoadFonts();

	SetupButtons();

	//printf(RESET_CURSOR_POSITION CLEAR_UNTIL_END);

	double timeSincePress = GetTime();
	
	while (!WindowShouldClose()) {

		if (GameVar.PlayBackgroundMusic) {
			
			CheckMusicStream(musicList);

		}
		TemporaryKeysCheck(&timeSincePress);

		CheckButtons(&timeSincePress);

		CheckTileStates();

		DrawScene();

		PrintDebug();
	}

	UnloadResources();

	CloseAudioDevice();

	CloseWindow();

	return 0;
}