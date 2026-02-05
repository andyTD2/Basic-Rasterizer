#include "TileManager.hpp"

TileManager::TileManager(int numTiles, int windowWidth, int windowHeight)
{
	tileLengthHorizontal = windowWidth / numTiles;
	tileLengthVertical = windowHeight / numTiles;
	tiles = std::vector<std::vector<Tile>>(numTiles, std::vector<Tile>(numTiles));

	for (int i = 0; i < numTiles; ++i)
	{
		for (int j = 0; j < numTiles; ++j)
		{
			Tile tile;
			tile.bLeft = i * tileLengthHorizontal - 1;
			tile.bRight = tile.bLeft + tileLengthHorizontal - 1;
			tile.bTop = j * tileLengthVertical - 1;
			tile.bBot = tile.bTop + tileLengthVertical - 1;
			tiles[i][j] = tile;
		}
	}

}

void TileManager::binTriangles(const std::vector<Triangle*> triList)
{
	//implemented using avx2
	//If we know the locations of the four corners(bounding box), then we know all the tiles that lie inbetween. No need to
	//check against every tile.
	__m128 tileDimensions = _mm_set_ps(tileLengthHorizontal, tileLengthHorizontal, tileLengthVertical, tileLengthVertical);
	for (auto& tri : triList)
	{
		__m128 tilePositionsAVX = _mm_div_ps(_mm_set_ps(tri->bLeft, tri->bRight, tri->bTop, tri->bBot), tileDimensions);
		float* tilePositions = (float*)&tilePositionsAVX;

		for (int i = tilePositions[3]; i <= tilePositions[2]; i++)
			for (int j = tilePositions[1]; j <= tilePositions[0]; ++j)
			{
				tiles[i][j].trianglesToRender.push_back(tri);
			}
	}
}

int TileManager::getTileWidth() const { return tileLengthHorizontal; }
int TileManager::getTileHeight() const { return tileLengthVertical; }