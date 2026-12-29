package game.organisms;

import java.util.Random;

public class OrganismList
{
	public enum organisms
	{
		HUMAN,
		WOLF,
		SHEEP,
		ANTELOPE,
		FOX,
		TURTLE,
		GRASS,
		SOW_THISTLE,
		GUARANA,
		BELLADONNA,
		HOGWEED
	}
	public static organisms getRandomOrganism()
	{
		Random random = new Random();
		return organisms.values()[random.nextInt(organisms.values().length)];
	}
}
