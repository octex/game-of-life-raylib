#include <raylib.h>

/*

	Descripcion de wikipedia:

Se trata de un juego de cero jugadores, lo que quiere decir que su evolución está determinada por el estado inicial y no necesita ninguna entrada de datos posterior.
El "tablero de juego" es una malla plana formada por cuadrados (las "células") que se extiende por el infinito en todas las direcciones.
Por tanto, cada célula tiene 8 células "vecinas", que son las que están próximas a ella, incluidas las diagonales.
Las células tienen dos estados: están "vivas" o "muertas" (o "encendidas" y "apagadas").
El estado de las células evoluciona a lo largo de unidades de tiempo discretas (se podría decir que por turnos).
El estado de todas las células se tiene en cuenta para calcular el estado de las mismas al turno siguiente.
Todas las células se actualizan simultáneamente en cada turno, siguiendo estas reglas:

Nace: Si una célula muerta tiene exactamente 3 células vecinas vivas "nace" (es decir, al turno siguiente estará viva).
Muere: una célula viva puede morir por uno de 2 casos:
Sobrepoblación: si tiene más de tres vecinos alrededor.
Aislamiento: si tiene solo un vecino alrededor o ninguno.
Vive: una célula se mantiene viva si tiene 2 o 3 vecinos a su alrededor.

*/

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450

typedef struct Vector2i {
	int x, y;
} Vector2i;

int main(void)
{
    const int screenWidth = SCREEN_WIDTH;
    const int screenHeight = SCREEN_HEIGHT;

    //int population = 3;
    int cells[SCREEN_HEIGHT][SCREEN_WIDTH] = {};
    int newCellsBuffer[SCREEN_HEIGHT][SCREEN_WIDTH] = {};


	for (int i = 0; i < SCREEN_HEIGHT; i++)
	{
			for (int j = 0; j < SCREEN_WIDTH; j++)
			{
					cells[i][j] = 0;
			}
	}

//    Vector2i *aliveCells = MemAlloc(sizeof(Vector2i) * population);
    //Vector2i* cellsToBorn;
    //Vector2i* cellsToDie;
    //int newPopulation = 0;
//    for (int i = 0; i < population; i++)
  //  {
//	cells[i].x = (int)(SCREEN_WIDTH / 2) + i;
//	cells[i].y = (int)(SCREEN_HEIGHT / 2) + i;
//	cells[cells[i].y][cells[i].x] = 1;
  //  }

	int middleX = (int)(SCREEN_WIDTH / 2);
	int middleY = (int)(SCREEN_HEIGHT / 2);

	cells[middleY][middleX] = 1;
	cells[middleY - 1][middleX] = 1;
	cells[middleY - 1][middleX - 1] = 1;
	cells[middleY + 1][middleX] = 1;
	cells[middleY][middleX + 1] = 1;

	for (int i = 0; i < SCREEN_HEIGHT; i++)
	{
			for (int j = 0; j < SCREEN_WIDTH; j++)
			{
					newCellsBuffer[i][j] = cells[i][j];
			}
	}


    InitWindow(screenWidth, screenHeight, "Game of life");

    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        //----------------------------------------------------------------------------------

	for (int i = 0; i < SCREEN_HEIGHT; i++)
	{
		for (int j = 0; j < SCREEN_WIDTH; j++)
		{
				int aliveNeighbours = 0;
				for (int y = -1; y < 2; y++)
				{
						for (int x = -1; x < 2; x++)
						{
							if ((x == 0 && y == 0) || i == 0 || j == 0 || i == SCREEN_HEIGHT - 1 || j == SCREEN_WIDTH - 1)
							{ continue; }
								if (cells[i + y][j + x] == 1)
								{
									aliveNeighbours++;
								}
						}
				}
				// Alive cell case
				if (cells[i][j] == 1)
				{
					if (aliveNeighbours < 2 || aliveNeighbours > 3)
					{
						newCellsBuffer[i][j] = 0;
					}
				}
				else
				{
					if (aliveNeighbours == 3)
					{
						newCellsBuffer[i][j] = 1;
					}
				}
		}
	}

	for (int i = 0; i < SCREEN_HEIGHT; i++)
	{
		for (int j = 0; j < SCREEN_WIDTH; j++)
		{
			cells[i][j] = newCellsBuffer[i][j];
		}
	}



        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(BLACK);
			for (int i = 0; i < SCREEN_HEIGHT; i++)
			{
					for (int j = 0; j < SCREEN_WIDTH; j++)
					{
							if (cells[i][j] == 1) {
								DrawPixel(j, i, WHITE);
							}
					}
			}
	    //DrawPixel(0, 0, WHITE);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }
    CloseWindow();

    return 0;
}
