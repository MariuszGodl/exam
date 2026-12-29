package game.organisms.plants;

import game.World;
import game.organisms.Organism;

import java.awt.*;

public class Guarana extends Plant
{
	public Guarana(World world, Point position)
	{
		super(world, position);
		nutrient = 3;
	}

	public Guarana(World world, Point position, int strength, int age)
	{
		super(world, position, strength, age);
	}

	@Override
	public Organism babyFactory(World world, Point position)
	{
		return new Guarana(world, position);
	}

	@Override
	public String toString()
	{
		return "Guarana";
	}
}
