package game;

import java.awt.*;
import java.util.ArrayList;
import java.util.Random;

public class Map implements Constants
{
	private final int x_tiles, y_tiles;
	private Tile[][] map;
	private final Point[] windRose = {NORTH, EAST, SOUTH, WEST};
	public Map(int x_tiles, int y_tiles)
	{
		this.x_tiles = x_tiles;
		this.y_tiles = y_tiles;
		this.createMap();
	}
	private void createMap()
	{
		map = new Tile[this.x_tiles][this.y_tiles];
		for (int y = 0; y < this.y_tiles; y++)
		{
			for (int x = 0; x < this.x_tiles; x++)
			{
				map[x][y] = new Tile(new Point(x,y), null);
			}
		}
	}
	public Tile getTile(Point point)
	{
		return map[point.x][point.y];
	}
	public ArrayList<Point> getTileInMap(Point point)
	{
		ArrayList<Point> validCoordinates = new ArrayList<>();
		for (Point direction : windRose)
		{
			Point newCoordinates = new Point(point.x + direction.x, point.y + direction.y);
			if (newCoordinates.x < 0 || newCoordinates.x >= this.x_tiles || newCoordinates.y < 0 || newCoordinates.y >= this.y_tiles)
			{
				continue;
			}
			validCoordinates.add(newCoordinates);
		}
		return (validCoordinates);
	}
	public Tile getExactTile(Point start, Point move)
	{
		ArrayList<Point> validCoordinates = getTileInMap(start);
		if (validCoordinates.isEmpty())
		{
			return map[start.x][start.y];
		}
		Point newCoordinates = new Point(start.x + move.x, start.y + move.y);
		if (newCoordinates.x < 0 || newCoordinates.x >= this.x_tiles || newCoordinates.y < 0 || newCoordinates.y >= this.y_tiles)
		{
			return map[start.x][start.y];
		}
		return map[newCoordinates.x][newCoordinates.y];

	}
	public Tile getRandomTile(Point point)
	{
		ArrayList<Point> validCoordinates = getTileInMap(point);
		if (validCoordinates.isEmpty())
		{
			return null;
		}
		Random rand = new Random();
		int randomIndex = rand.nextInt(validCoordinates.size());
		return map[validCoordinates.get(randomIndex).x][validCoordinates.get(randomIndex).y];
	}
	public Tile getRandomTileForBaby(Point dad, Point mum)
	{
		ArrayList<Point> validCoordinates = getTileInMap(dad);
		ArrayList<Point> validCoordinatesSecond = getTileInMap(mum);
		validCoordinates.addAll(validCoordinatesSecond);
		if (dad.x == mum.x)
		{
			validCoordinates.removeIf(place -> place.x == dad.x);
		}
		else if (dad.y == mum.y)
		{
			validCoordinates.removeIf(place -> place.y == dad.y);
		}
		validCoordinates.removeIf(place -> this.getTile(place).getOrganism() != null);
		if (validCoordinates.isEmpty())
		{
			return null;
		}
		Random rand = new Random();
		int randomIndex = rand.nextInt(validCoordinates.size());
		return map[validCoordinates.get(randomIndex).x][validCoordinates.get(randomIndex).y];
	}
	public Tile getRandomEmptyTile(Point point)
	{
		ArrayList<Point> validCoordinates = getTileInMap(point);
		validCoordinates.removeIf(place -> this.getTile(place).getOrganism() != null);
		if (validCoordinates.isEmpty())
		{
			return null;
		}
		Random rand = new Random();
		int randomIndex = rand.nextInt(validCoordinates.size());
		return map[validCoordinates.get(randomIndex).x][validCoordinates.get(randomIndex).y];
	}
	public Tile getRandomWeakerTile(Point point)
	{
		ArrayList<Point> validCoordinates = getTileInMap(point);
		validCoordinates.removeIf(place -> this.getTile(place).getOrganism() != null && this.getTile(point).getOrganism().getStrength() < this.getTile(place).getOrganism().getStrength());
		if (validCoordinates.isEmpty())
		{
			return map[point.x][point.y];
		}
		Random rand = new Random();
		int randomIndex = rand.nextInt(validCoordinates.size());
		return map[validCoordinates.get(randomIndex).x][validCoordinates.get(randomIndex).y];
	}
	public ArrayList<Point> getAnimalsAround(Point point)
	{
		ArrayList<Point> validCoordinates = getTileInMap(point);
		validCoordinates.removeIf(place -> this.getTile(place).getOrganism() == null || !this.getTile(place).getOrganism().isAnimal());
		return validCoordinates;
	}
	public ArrayList<Point> getOrganismsAround(Point point)
	{
		ArrayList<Point> validCoordinates = getTileInMap(point);
		validCoordinates.removeIf(place -> this.getTile(place).getOrganism() == null);
		return validCoordinates;
	}
	public Point[] getWindRose()
	{
		return windRose;
	}
	public int getX_tiles()
	{
		return x_tiles;
	}
	public int getY_tiles()
	{
		return y_tiles;
	}
}
