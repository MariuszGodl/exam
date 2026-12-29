package game.organisms.plants;

import game.Tile;
import game.World;
import game.organisms.Organism;

import java.awt.*;
import java.util.Random;

public abstract class Plant extends Organism
{
	protected int sowingChance = 10;
	protected int sowingAttempts = 1;

	public Plant(World world, Point position)
	{
		super(world, position);
		strength = 0;
		initiative = 0;
	}

	public Plant(World world, Point position, int strength, int age)
	{
		super(world, position, strength, age);
	}

	public void action()
	{
		int sowingProbability;
		if (this.isAlive())
		{
			this.setAge(this.getAge() + 1);
			world.moveToQueue(this);
			for (int sow = 0; sow < this.getSowingAttempts(); sow++)
			{
				sowingProbability = new Random().nextInt(100);
				Tile seedlingHome = world.getMap().getRandomEmptyTile(this.getPosition());
				if (sowingProbability < this.getSowingChance() && seedlingHome != null)
				{
					this.sow(seedlingHome);
				}
			}
		}
	}
	protected void sow(Tile seedlingHome)
	{
		Organism seedling = this.babyFactory(world, seedlingHome.getPosition());
		seedlingHome.setOrganism(seedling);
		world.bornToQueue(seedling);
		System.out.println(this + " from (" + this.getPosition().x + "," + this.getPosition().y + ")"
				+ " sowed " + seedling + " at (" + seedling.getPosition().x + "," + seedling.getPosition().y + ")");
	}

	public int getSowingAttempts()
	{
		return sowingAttempts;
	}

	public int getSowingChance()
	{
		return sowingChance;
	}
}
