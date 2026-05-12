#include "GameCode.h"



internal void
GameOutputSound(Game_Sound_Output_Buffer*SoundBuffer, int ToneHz)
{
	local_persist real32 tSine;
	int16 Volume = 3000;

	int WavePeriod = SoundBuffer->SamplesPerSecond/ ToneHz;
	int16 *SampleOut = SoundBuffer->Samples;

	for (int SampleIndex = 0; SampleIndex < SoundBuffer->SampleCount; ++SampleIndex)
	{
		real32 SineValue = sinf(tSine) ;

		int16 SampleValue = (int16)(SineValue * Volume);
		*SampleOut++ = SampleValue;
		*SampleOut++ = SampleValue;
		tSine += 2.0f * Pi32 / (real32) WavePeriod;
		if (tSine > 2.0f * Pi32)
		{
			tSine -= 2.0f * Pi32;
		}
	
	}
}

internal void
RenderCode(game_offscreen_buffer* Buffer, int BlueOffset, int GreenOffset)
{
	Buffer->BytesPerPixel = 4;


	uint8* Row = (uint8*)Buffer->BitMapMemory;
	for (int Y = 0;
		Y < Buffer->Height;
		++Y) {
		uint32* Pixel = (uint32*)Row;
		for (int X = 0;
			X < Buffer->Width;
			++X)
		{
			uint8 Green = (uint8)(Y + GreenOffset) ;
			uint8 Blue = (uint8)(Y + BlueOffset) ;
			uint8 Red = (uint8)(Y) ;
			//*Pixel++ = ((Blue << 8) | Green); // to fix the little endian change that was enforced by windows when writing to register 
					*Pixel++ = (Blue << 0) | (Green<< 8) | (Red<< 16);
			/*	uint8 Color = (uint8)(
					128.0f + (128.0f * (tan(X / 32.0f))) +
					128.0f + (128.0f * sin(Y / 8.0f)) +
					128.0f + (128.0f * sin((X  + GreenOffset) / 32.0f))
					) / 2;*/

					// BB GG RR AA
		}
		Row += Buffer->Pitch;
	}
}


internal void
DrawPixel(game_offscreen_buffer* Buffer, int X, int Y, uint8 R, uint8 G, uint8 B)
{
	if ((X < 0) || (Y < 0) || (X >= Buffer->Width) || (Y >= Buffer->Height)) return;
	uint8* Row = (uint8*)Buffer->BitMapMemory + Y * Buffer->Pitch;
	uint32* Pixel = (uint32*)Row + X;
	*Pixel = (B << 0) | (G << 8) | (R << 16);
}


internal void
DrawRect(game_offscreen_buffer* Buffer, int CX, int CY, int HalfSize, uint8 R, uint8 G, uint8 B)
{
	for (int y = -HalfSize*2; y <= HalfSize*2; ++y) {
		for (int x = -HalfSize*2; x <= HalfSize*2; ++x) {
			DrawPixel(Buffer, CX + x, CY + y, R, G, B);
		}
	}
}



//concept is to draw newest first (brightest), oldest last (fading)... like a trail basically 
internal void
RenderTrail(game_offscreen_buffer* Buffer, game_state* State)
{
	int count = State->TrailCount;
	if (count <= 0) return;
	for (int i = 0; i < count; ++i)
	{
		// index of the i-th newest: head - 1 - i
		int idx = State->TrailHead - 1 - i;
		if (idx < 0) idx += TRAIL_LENGTH;
		pixel_pos p = State->Trail[idx];


		float t = 1.0f - ((float)i / (float)count); // 1.0 newest  0.0 oldest. oldest is dying
		uint8 R = (uint8)(255.0f * t);
		uint8 G = (uint8)(130.0f * t);
		uint8 B = (uint8)(170.0f * t);

		// size fades with age 
		int size = 2 + (int)(2.0f * t); // ranges 1 -- 3
		DrawRect(Buffer, p.x, p.y, size, R, G, B);
	}
}

void GameUpdateAndRender(game_memory *Memory,game_input* Input,
                    game_offscreen_buffer* buffer,
                    Game_Sound_Output_Buffer* SoundBuffer)
{
            Assert(sizeof(game_state) <= Memory->PermanentStorageSize);
            game_state *GameState = (game_state*)Memory->PermanentStorage;
			 game_controller_input* Input0 = &Input->Controllers[0];

            if(!Memory->IsInit)
          {
           // char *FileName ="test.bmp";
            
            GameState->ToneHz = 256;
            GameState->GreenOffset = 0;
            GameState->BlueOffset = 0;

			GameState->PlayerX = buffer->Width * 0.5f;
			GameState->PlayerY = buffer->Height * 0.5f;
			GameState->TrailHead = 0;
			GameState->TrailCount = 0;


			Memory->IsInit = true;
          }
	 if (Input0->isAnalogue) 
	 {
		
		 float stickX = Input0->EndX; 
		 float stickY = Input0->EndY; 

		 
		 const float speed = 4.0f;
		 GameState->PlayerX += stickX * speed;
		 GameState->PlayerY -= stickY * speed; 

		
		 if (GameState->PlayerX < 0.0f) GameState->PlayerX = 0.0f;
		 if (GameState->PlayerY < 0.0f) GameState->PlayerY = 0.0f;
		 if (GameState->PlayerX > (float)(buffer->Width - 1))  GameState->PlayerX = (float)(buffer->Width - 1);
		 if (GameState->PlayerY > (float)(buffer->Height - 1)) GameState->PlayerY = (float)(buffer->Height - 1);

	
		 int writeIndex = GameState->TrailHead;
		 GameState->Trail[writeIndex].x = (int)(GameState->PlayerX + 0.5f);
		 GameState->Trail[writeIndex].y = (int)(GameState->PlayerY + 0.5f);
		 GameState->TrailHead = (GameState->TrailHead + 1) % TRAIL_LENGTH;
		 if (GameState->TrailCount < TRAIL_LENGTH) ++GameState->TrailCount;
		 GameState->ToneHz = 256 + (int)120.0f * (Input0->Down.EndedDown);
		 GameState->BlueOffset += (int)4.0f * (stickY);
	 }
	 else
	 {
	 }
	 //Input0->Down.EndedDown;
	 //Input.AButtonHalfTransitionCount;

	 if (Input0->Down.EndedDown) {
		 GameState->BlueOffset -= 1;
	 }else if (Input0->Up.EndedDown) {
		 GameState->GreenOffset -= 1;
	 }
	

	 GameOutputSound(SoundBuffer,GameState->ToneHz);

	 RenderCode(buffer,GameState->BlueOffset,GameState-> GreenOffset);
	 RenderTrail(buffer, GameState);
	 DrawRect(buffer,
		 (int)(GameState->PlayerX + 0.5f),
		 (int)(GameState->PlayerY + 0.5f),
		 2, 255, 140, 40);

}
