package game;

import game.organisms.Organism;
import game.organisms.OrganismList;
import game.organisms.animals.*;
import game.organisms.plants.*;

import java.awt.*;
import java.awt.event.KeyEvent;
import java.io.*;
import java.util.ArrayList;
import java.util.List;
import java.util.Collections;
import java.util.Comparator;
import java.util.Random;

public class World implements Constants
{
	private final int tilesX, tilesY;
	private final Random random = new Random();
	private Map map;
	private int turn = 0;
	private final ArrayList<Organism> moveQueue = new ArrayList<>();
	private ArrayList<Organism> turnQueue = new ArrayList<>();
	private final ArrayList<Organism> dieQueue = new ArrayList<>();
	private final ArrayList<Organism> bornQueue = new ArrayList<>();
	private Point key;
	private boolean mainCharacterAlive = false, mainCharacterPurge = false;


	public World(int width, int height)
	{
		this.tilesX = width;
		this.tilesY = height;
		this.createWorld(tilesX, tilesY, turn, false);
	}
	private void createWorld(int tilesX, int tilesY, int turn, boolean load)
	{
		//clear all queues
		turnQueue.clear();
		moveQueue.clear();
		bornQueue.clear();
		dieQueue.clear();
		this.turn = turn;
		this.map = new Map(tilesX, tilesY);
		if (load) //if game is being loaded, do not create new animals
		{
			return;
		}
		Point point = new Point(random.nextInt(tilesX), random.nextInt(tilesY));
		Tile tile = map.getTile(point);
		int occupation = (int) (tilesX * tilesY * POPULATION);
		int number_of_organisms = 1;
		addOrganism(tile, new Human(this, point));
		this.mainCharacterAlive = true;
		while (number_of_organisms < occupation)
		{
			point = new Point(random.nextInt(tilesX), random.nextInt(tilesY));
			tile = map.getTile(point);
			if (tile.getOrganism() == null)
			{
				addOrganism(tile, null);
				number_of_organisms++;
			}
		}
	}
	public void addOrganism(Tile tile, Organism organism)
	{
		if (organism == null)
		{
			switch (OrganismList.getRandomOrganism())
			{
				case WOLF -> organism = new Wolf(this, tile.getPosition());
				case SHEEP -> organism = new Sheep(this, tile.getPosition());
				case ANTELOPE -> organism = new Antelope(this, tile.getPosition());
				case FOX -> organism = new Fox(this, tile.getPosition());
				case TURTLE -> organism = new Turtle(this, tile.getPosition());
				case GRASS -> organism = new Grass(this, tile.getPosition());
				case SOW_THISTLE -> organism = new Sow_thistle(this, tile.getPosition());
				case GUARANA -> organism = new Guarana(this, tile.getPosition());
				case BELLADONNA -> organism = new Belladonna(this, tile.getPosition());
				case HOGWEED -> organism = new Hogweed(this, tile.getPosition());
			}
		}
		tile.setOrganism(organism);
		bornQueue.add(organism);
	}
	public void makeTurn()
	{
		System.out.println("---Turn " + this.getTurn() +"---");
		for (Organism organism : turnQueue) //for every organism in queue for turn do its action
		{
			organism.action();
		}
		this.prepareNewTurn();
		this.setTurn(this.getTurn() + 1);
	}
	private void prepareNewTurn()
	{
		turnQueue.clear();
		turnQueue.addAll(moveQueue);
		turnQueue.addAll(bornQueue);
		turnQueue.removeAll(Collections.singletonList(null)); //delete all multiple organism
		turnQueue = sort(turnQueue);
		moveQueue.clear();
		bornQueue.clear();
		dieQueue.clear();
		this.setMainCharacterPurge(false);
		System.out.print("\n");
	}
	private static ArrayList<Organism> sort(ArrayList <Organism> toSort)
	{
		Comparator<Organism> compareInitiative = Comparator.comparing(Organism::getInitiative);
		Comparator<Organism> compareAge = Comparator.comparing(Organism::getAge);
		Comparator<Organism> compare = compareInitiative.thenComparing(compareAge);
		List<Organism> sortedList = toSort.stream().sorted(compare.reversed()).toList();
		return new ArrayList<>(sortedList);
	}
	public Map getMap()
	{
		return map;
	}
	public void moveToQueue(Organism toMove)
	{
		moveQueue.add(toMove);
	}
	public void bornToQueue(Organism toBorn)
	{
		bornQueue.add(toBorn);
	}
	public void swap(Tile from, Tile to)
	{
		Organism temp = from.getOrganism();
		from.setOrganism(to.getOrganism());
		to.setOrganism(temp);
	}
	public void kill(Organism defender)
	{
		System.out.println(defender + " lies dead at (" + defender.getPosition().x + "," + defender.getPosition().y + ")");
		defender.setAlive(false);
		this.getMap().getTile(defender.getPosition()).setOrganism(null);
		if (defender instanceof Human)
		{
			this.mainCharacterAlive = false;
		}
	}
	public void keyPressed(int keyCode)
	{
		switch (keyCode)
		{
			case KeyEvent.VK_UP -> this.setKey(NORTH);
			case KeyEvent.VK_DOWN -> this.setKey(SOUTH);
			case KeyEvent.VK_LEFT -> this.setKey(WEST);
			case KeyEvent.VK_RIGHT -> this.setKey(EAST);
			case KeyEvent.VK_SPACE ->  this.setKey(STAY);
			case KeyEvent.VK_P -> { this.setKey(STAY);
				System.out.println("Special ability time!");
				this.setMainCharacterPurge(true);
			}
		}
	}
	public boolean isMainCharacterAlive()
	{
		return mainCharacterAlive;
	}
	public boolean isMainCharacterPurge()
	{
		boolean isPurgeTime = mainCharacterPurge;
		setMainCharacterPurge(false);
		return isPurgeTime;
	}
	public void setMainCharacterPurge(boolean mainCharacterPurge)
	{
		this.mainCharacterPurge = mainCharacterPurge;
	}
	public void setKey(Point key)
	{
		this.key = key;
	}
	public Point getKey()
	{
		return key;
	}
	public int getTilesX()
	{
		return tilesX;
	}
	public int getTilesY()
	{
		return tilesY;
	}
	public void setTurn(int turn)
	{
		this.turn = turn;
	}
	public int getTurn()
	{
		return turn;
	}
	public void save(File file) throws IOException
	{
		StringBuilder str = new StringBuilder();
		str.append(this.getTurn());
		str.append("\n");
		str.append(this.getMap().getX_tiles());
		str.append("\n");
		str.append(this.getMap().getY_tiles());
		str.append("\n");
		for (Organism organism : turnQueue)
		{
			if (organism.isAlive())
			{
				str.append(organism.toSave());
			}
		}
		BufferedWriter writer = new BufferedWriter(new FileWriter(file));
		writer.write(str.toString());
		writer.close();
	}
	public void open(File file) throws IOException
	{
		BufferedReader reader = new BufferedReader(new FileReader(file));
		int ability_time = 0, ability_cool_down = 0;
		int turn = Integer.parseInt(reader.readLine());
		int tilesX = Integer.parseInt(reader.readLine());
		int tilesY = Integer.parseInt(reader.readLine());
		this.createWorld(tilesX, tilesY, turn, true);
		String line;
		while ((line = reader.readLine()) != null) {
			String name = line;
			int age = Integer.parseInt(reader.readLine());
			int x = Integer.parseInt(reader.readLine());
			int y = Integer.parseInt(reader.readLine());
			int strength = Integer.parseInt(reader.readLine());
			if (name.equals("Human"))
			{
				ability_time = Integer.parseInt(reader.readLine());
				ability_cool_down = Integer.parseInt(reader.readLine());
			}
			Point position = new Point(x, y);
			Organism.load(name, age, position, strength, ability_time, ability_cool_down);
		}
		reader.close();
	}
}
