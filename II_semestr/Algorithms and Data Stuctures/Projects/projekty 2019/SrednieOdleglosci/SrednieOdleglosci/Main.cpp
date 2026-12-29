#include <cassert>
#include <limits>
#include <cstdlib>
#include <cmath>
#include <iostream>
using namespace std;

#define min(a,b) ((a) < (b) ? (a) : (b))
#define max(a,b) ((a) > (b) ? (a) : (b))

//TODO: u¿yæ printf zamiast cout


int distanceBetweenPointsAsKing(int x1, int y1, int x2, int y2, int k, int length)
{
	int minX = min(x1, x2);
	int maxX = max(x1, x2);
	int minY = min(y1, y2);
	int maxY = max(y1, y2);

	int xDiff = maxX - minX;
	int yDiff = maxY - minY;

	if (k == 0)
	{
		if (xDiff == yDiff)
		{
			return xDiff;
			//return sqrt(abs(x2-x1)*abs(x2-x1)+abs(y2-y1)*abs(y2-y1));
		}
		if (xDiff < yDiff) // mozna isc na ukos maksymalnie tyle ile wynosi roznica miedzy wspolrzednymi X
		{
			int tmpMaxY = minY + xDiff; // wspolrzedna Y punktu posredniego
			return xDiff + (maxY - tmpMaxY); // droga na ukos + odleglosc od punktu posredniego do konca
		}
		else  // mozna isc na ukos maksymalnie tyle ile wynosi roznica miedzy wspolrzednymi Y
		{
			int tmpMaxX = minX + yDiff;
			return yDiff + (maxX - tmpMaxX);
		}
	}
	else if (k == 1)
	{
		int newDiffX = (length - maxX) + minX;
		if (newDiffX < xDiff) xDiff = newDiffX;  // mozna isc na ukos przy uzyciu utozsamienia bokow (lewego i prawego)
		if (xDiff == yDiff) return xDiff;
		if (xDiff < yDiff)
		{
			int tmpMaxY = minY + xDiff;
			return xDiff + (maxY - tmpMaxY);
		}
		else
		{
			int newTmpMaxX = length - yDiff;
			int tmpMaxX = minX + yDiff;
			if (newTmpMaxX > tmpMaxX)
			{
				return yDiff + newTmpMaxX - maxX;
			}
			return yDiff + (maxX - tmpMaxX);
		}
	}
	else //if (k == 2) 
	{
		int Diff1 = x2 - x1;
		int Diff2 = y2 - y1;
		if (abs(Diff1) >= abs(Diff2)) return abs(Diff1)+1;
		else return abs(Diff2)+1; 

		/*int Diff1 = x1 - (length/2);
		int Diff2 = y1 - (length/2);
		if (abs(Diff1) >= abs(Diff2))return abs(Diff1);
		else return abs(Diff2);*/


		/*int Diff1 = min(x1, y1);
		int Diff2 = min(length - x2, length - y2);
		return (Diff1 + Diff2)/2 +1;
		*/

		/*int x3 = x1 + length;
		int y3 = y1 + length;
		int Diff1 = min(abs(x2 - x1), abs(y2 - y1));
		int Diff2 = min(abs(x3 - x2), abs(y3 - y2));
		int Diff3 = max(Diff1, Diff2);
		return Diff3;*/

		/*int newDiffX = (length - maxX) + minX;
		int newDiffY = (length - maxY) + minY;
		//if (newDiffX < xDiff) xDiff = newDiffX;  // mozna isc na ukos przy uzyciu utozsamienia bokow (lewego i prawego)
		//if (newDiffY < yDiff) yDiff = newDiffY;
		if (xDiff == yDiff) return xDiff;
		if (newDiffX == newDiffY) return newDiffX;
		if (newDiffX == yDiff) return yDiff;
		if (xDiff == newDiffY) return xDiff;


		if (xDiff < yDiff)
		{
			int newTmpMaxY = length - xDiff;
			int tmpMaxY = minY + xDiff;
			if (newTmpMaxY > tmpMaxY)
			{
				return xDiff + newTmpMaxY - maxY;
			}
			return newDiffX + (maxY - tmpMaxY);
		}
		else //xDiff>yDiff
		{
			int newTmpMaxX = length - yDiff;
			int tmpMaxX = minX + yDiff;
			if (newTmpMaxX > tmpMaxX)
			{
				return yDiff + newTmpMaxX - maxX;
			}
			return newDiffY + (maxX - tmpMaxX);
		}*/

		/*
		if (xDiff < yDiff)
		{
			int newTmpMaxY = length - xDiff;
			int tmpMaxY = minY + xDiff;
			if(newTmpMaxY > tmpMaxY)
			{
				 return xDiff + newTmpMaxY - maxY;
			}
			return xDiff + (maxY - tmpMaxY);
		}
		else
		{
			int newTmpMaxX = length - yDiff;
			int tmpMaxX = minX + yDiff;
			if(newTmpMaxX > tmpMaxX)
			{
				 return yDiff + newTmpMaxX - maxX;
			}
			return yDiff + (maxX - tmpMaxX);
		}*/
	}
}

int distanceBetweenPointsAsStraightHalfking(int x1, int y1, int x2, int y2, int k, int length)
{
	if (k == 0)
		return abs(x2 - x1) + abs(y2 - y1);
	else if (k == 1)
		return min(abs(x2 - x1), min(x1, x2) + (length - max(x1, x2))) + abs(y2 - y1);
	else // for k == 2
		return min(abs(x2 - x1), min(x1, x2) + (length - max(x1, x2))) + min(abs(y2 - y1), min(y1, y2) + (length - max(y1, y2)));
}

double distanceBetweenPointsDiagonalHalfking(int x1, int y1, int x2, int y2, int k, int length)
{
	int minX = min(x1, x2);
	int maxX = max(x1, x2);
	int minY = min(y1, y2);
	int maxY = max(y1, y2);

	int xDiff = maxX - minX;
	int yDiff = maxY - minY;

	int minDiff = min(xDiff, yDiff);

	//ponizsze 2 linijki - test 7
	if(k==0 || (k==2  && length%2==0)) return std::numeric_limits<double>::infinity();
	if (k == 2 && length % 2 == 1) return length / 2;
	//dotad
	if (k == 0)
	{
		if (xDiff == yDiff)
		{
			return xDiff;
		}
		if (xDiff % 2 != 0 || yDiff % 2 != 0)
			return std::numeric_limits<double>::infinity();

		return max(xDiff, yDiff);
	}
	else if (k == 1)
	{
		if (length % 2 == 0) return std::numeric_limits<double>::infinity();
		int newxDiff = (length - maxX) + minX;
		if (xDiff == yDiff) return xDiff;
		if (newxDiff == yDiff) return newxDiff;
		int newminDiff = min(newxDiff, yDiff);
		return newminDiff;
	}
	else //if (k == 2)
	{
		if (length % 2 == 0) return std::numeric_limits<double>::infinity();
		int newxDiff = (length - maxX) + minX;
		int newyDiff = (length - maxY) + minY;
		if (newxDiff == newyDiff) return newxDiff;
		if (xDiff == newyDiff) return xDiff;
		if (xDiff == yDiff) return xDiff;
		if (newxDiff == yDiff) return newxDiff;
		int newminDiff = min(newxDiff, newyDiff);
		//	int newmaxDiff = max(newxDiff, newyDiff);

		return newminDiff;
		/*
				int tmpX = minX + minDiff;
				int tmpY = minY + minDiff;

				int oldMinX = minX;
				int oldMaxX = maxX;
				minX = min(tmpX, oldMinX);
				maxX = max(tmpX, oldMaxX);

				//return minDiff + (maxX-minX);
				return minDiff + (y);
		*/
	}
}

void meanDistanceAsKing(int dimensions, int length, int k)
{
	int distancesSum = 0;
	/*double dzielenie = length / 2;
	int halfPoint = round(dzielenie); //dzielenie intow
	if (halfPoint < round(length / 2)) halfPoint += 1;*/

	for (int i = 0; i < length; i++)
	{
		for (int j = 0; j < length; j++)
		{

			for (int i2 = 0; i2 < length; i2++)
			{
				for (int j2 = 0; j2 < length; j2++)
				{
					if (i == i2 && j == j2) //by³o !
					{
						continue; //bylo tu zamiast nizej
					}
					if(k==2) distancesSum += distanceBetweenPointsAsKing(i, j, (length/2), (length / 2), k, length);
					else distancesSum += distanceBetweenPointsAsKing(i, j, i2, j2, k, length);
				}
			}

		}
	}
	double n = length * length;
	double result = ((1 / (n * (n - 1))) * distancesSum); //mean path length
	double epsilon = 0.0000005;
	if (floor(result + epsilon) > floor(result)) result += epsilon;
	cout << floor(result) << endl;
}


void meanDistanceAsStraightHalfking(int dimensions, int length, int k)
{
	int distancesSum = 0;
	for (int i = 0; i < length; i++)
	{
		for (int j = 0; j < length; j++)
		{

			for (int i2 = 0; i2 < length; i2++)
			{
				for (int j2 = 0; j2 < length; j2++)
				{
					if (!(i == i2 && j == j2))
					{
						distancesSum += distanceBetweenPointsAsStraightHalfking(i, j, i2, j2, k, length);
					}
				}
			}

		}
	}
	double n = length * length;
	double result = ((1 / (n * (n - 1))) * distancesSum);
	double epsilon = 0.0000005;
	if (floor(result + epsilon) > floor(result)) result += epsilon;
	cout << floor(result) << endl;

}

void meanDistanceAsDiagonalHalfking(int dimensions, int length, int k)
{
	int distancesSum = 0;
	for (int i = 0; i < length; i++)
	{
		for (int j = 0; j < length; j++)
		{

			for (int i2 = 0; i2 < length; i2++)
			{
				for (int j2 = 0; j2 < length; j2++)
				{
					if (!(i == i2 && j == j2))
					{
						double dist = distanceBetweenPointsDiagonalHalfking(i, j, i2, j2, k, length);
						if (dist == std::numeric_limits<double>::infinity())
						{
							cout << "Inf" << endl;
							return;
						}
						distancesSum += (int)dist;
					}
				}
			}

		}
	}
	double n = length * length; 
	double result = ((1 / (n * (n - 1))) * distancesSum);
	double epsilon = 0.0000005; //konieczne w zwi¹zku z problami z zaokr¹glaniem
	if (floor(result + epsilon) > floor(result)) result += epsilon;
	cout << floor(result) << endl;
}

void meanDistance(int dimensions, int length, int k, int h)
{
	switch (h)
	{
	case 0: return meanDistanceAsKing(dimensions, length, k);
	case 1: return meanDistanceAsStraightHalfking(dimensions, length, k);
	case 2: return meanDistanceAsDiagonalHalfking(dimensions, length, k);
	}
}

int main()
{
	//cout << distanceBetweenPointsAsKing(0, 3, 4, 4, 1 ,6) << endl;

	int numberOfLines;
	cin >> numberOfLines;

	for (int i = 0; i < numberOfLines; i++)
	{
		int dimensions, length, k, h;
		cin >> dimensions >> length >> k >> h;
		//if(i>6) cout << dimensions << " " << length << " " << k << " " << h << endl;
		meanDistance(dimensions, length, k, h);
		//2 18 0 1
	}
	//system("pause");
	return 0;
}
// i>15?,13+(nastepne 6 przykladow)