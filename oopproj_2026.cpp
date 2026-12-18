#include <iostream>
#include <string>
#include <ctime>
#include <vector>
#include <cstdlib>

//We don't need a bare world object class object, thus we declare it as an abstract class
class WorldObject
{
	//
	//
	//REMEMBER TO LATER CONSIDER ADDING DIRECTLY THE POSITION OF A WORLD OBJECT
	//AS A DATA MEMBER OF OUR WORLD OBJECTS !!!!!!
	//
	//
	
	virtual void print() = 0;	//We declare this print method just to make WorldObject abstract, it's of no farther use

	protected:
		std::string ID;
		char glyph;
}

//We also use an abstract class MovingObjects as a template for our actual moving object classes so we don't have to repeat
//speed and direction as data members in each subclass
class MovingObject : public WorldObject
{
	virtual void print() = 0;	//Same with the print of WorldObject

	protected:
		unsigned int speed;
		char direction;
}

class ParkedCar : public WorldObject
{
	public:

		ParkedCar(const unsigned int& num)
			: ID("ParkedCar" + std::to_string(num)), glyph('P')
		{
			std::cout<<"A new parked car was just created!"<<std::endl;
		}
}

//Do we really need this? Isn't glyph enough to determine traffic signs even if we later add more?
class TrafficSign : public WorldObject
{
	virtual void print() = 0;

	protected:
		std::string sign;
}
//////////////////////////////////////////////////////////////////////////////////////////////////


class StopSign : public TrafficSign
{
	public:

		StopSign(const unsigned int& num)
			: ID("StopSign" + std::to_string(num)), glyph('S'), sign("STOP")
		{
			std::cout<<"A new stop sign was just created!"<<std::endl;
		}
}

class TrafficLight : public WorldObject
{
	private:
		char light	//We will use the characters R, Y and G for the lights RED, YELLOW and GREEN
	
	public:

		TrafficLight(const unsigned int& num)
			: ID("TrafficLight" + std::to_string(num)), glyph('R')
		{
			std::cout<<"A new traffic light was just created!"<<std::endl;
		}

		void update_status()
		{
			//
			//We might update this to add here the mechanism for the ticks per light color
			//

			if(this->light == 'R')
			{
				this->light = 'G';
			}
			else if(this->light == 'G')
			{
				this->light = 'Y';
			}
			else if(this->light == 'Y')
			{
				this->light = 'R';
			}
		}
}

class GridCell
{
	private:
		unsigned int dimX;
		unsigned int dimY;
		//std::string object_at_cell;
	public:
		GridCell(const unsigned int& dimx, const unsigned int& dimy)
			: dimX(dimx), dimY(dimy)
		{
			//std::cout<<"A Grid Cell was just constructed!"<<std::endl;
		}

		void get_position(const unsigned int& dimx, const unsigned int& dimy) const
		{
			dimx = this->dimX; dimy = this->dimY;
		}
}

class GridWorld
{
	private:
		std::vector<GridCell> GridCells;	//We will utilize a vectore to store all the grid cells our grid world is made of
		//std::vector<WorldObjects> objects;

	public:

		GridWorld(const unsigned int& dimX, const unsigned int& dimY)
		{
			this->GridCells.reserve(dimX*dimY);

			unsigned int x = dimX-1;
			unsigned int y = dimY-1;
			for(unsigned int i=0; i<(dimX*dimY); ++i)
			{
				this->GridCells.emplace_back(x, y);

				if(x > 0)
				{
					--x;	
				}
				else
				{
					x = dimX;
					
					if(y >= 0) {--y;}
				}
			}
		}
}

void printHelp()	//Just used the default example given in the project's presentation pdf
{
	std::cout << " Self−Driving Car Simulation " << std::endl;
	std::cout << "Usage: " << std::endl;
	std::cout << " −−seed <n> Random seed (default: current time ) " << std::endl;
	std::cout << " −−dimX <n> World width (default: 40) " << std::endl;
	std::cout << " −−dimY <n> World height (default: 40) " << std::endl;
	std::cout << " −−numMovingCars <n> Number of moving cars (default: 3) " << std::endl;
	std::cout << " −−numMovingBikes <n> Number of moving bikes (default: 4) " << std::endl;
	std::cout << " −−numParkedCars <n> Number of parked cars (default: 5) " << std::endl;
	std::cout << " −−numStopSigns <n> Number of stop signs (default: 2) " << std::endl;
	std::cout << " −−numTrafficLights <n> Number of traffic lights (default: 2) " << std::endl;
	std::cout << " −−simulationTicks <n> Maximum simulation ticks (default: 100) " << std::endl;
	std::cout << " −−minConfidenceThreshold <n> Minimum confidence cutoff (default: 40) " << std::endl;
	std::cout << " −−gps <x1 > <y1 > [ x2 y2 ... ] GPS target coordinates (required) " << std::endl;
	std::cout << " −−help Show this help message " << std::endl << std::endl;
	std::cout << "Example usage: " << std::endl;
	std::cout << "./oopproj_2026 −−seed 12 −−dimY 50 −− gps 10 20 32 15 " << std::endl;
}

int main(int argc, char* argv[])
{

	if(argc<2)
	{
		std::cout<<"At least the GPS target coordinates or argument --help are required!"<<std::endl;
		return 1;
	}

	//We will first initialize the seed with our current time
	
	time_t current_time;
	time(&current_time);	//We get current time, it also includes current date
	unsigned int seed = current_time;

	//We first initialize our dimentions as the default value
	unsigned int dimX = 40;
	unsigned int dimY = 40;

	//We initialize the number of world objects
	unsigned int numMovingCars = 3;
	unsigned int numMovingBikes = 4;
	unsigned int numParkedCars = 5;
	unsigned int numStopSigns = 2;
	unsigned int numTrafficLights = 2;
	unsigned int simulationTicks = 100;
	unsigned int minConfidenceThreshold = 40;

	std::vector<std::vector<int>> target_coordinates;

	//For each command line argument we check whether it is one of our simulation program parameters
	for(int i=1; i<argc; ++i)
	{

		//We make the C string argument into an C++ standard library string so we can easily work with it
		std::string argument = std::string(argv[i]);

		//If the argument turns out to be one of our expected parameters (except for --gps) we look at the 
		//exact next argument index and take it's value
		
		//For this implementation of parameter gathering, we don't check whether the values exist on the next index position
		//we assume the user always passes the value to the right of the parameter

		if(argument == "--seed")
		{
			seed = atoi(argv[i+1]);
		}
		else if(argument == "--dimX")
		{
			dimX = atoi(argv[i+1]);
		}
		else if(argument == "--dimY")
		{
			dimY = atoi(argv[i+1]);
		}
		else if(argument == "--numMovingCars")
		{
			numMovingCars = atoi(argv[i+1]);
		}
		else if(argument == "--numMovingBikes")
		{
			numMovingBikes = atoi(argv[i+1]);
		}
		else if(argument == "--numParkedCars")
		{
			numParkedCars = atoi(argv[i+1]);
		}
		else if(argument == "--numStopSigns")
		{
			numStopSigns = atoi(argv[i+1]);
		}
		else if(argument == "--numTrafficLights")
		{
			numTrafficLights = atoi(argv[i+1]);
		}
		else if(argument == "--simulationTicks")
		{
			simulationTicks = atoi(argv[i+1]);
		}
		else if(argument == "--minConfidenceThreshold")
		{
			minConfidenceThreshold = atoi(argv[i+1]);
		}

		//For --gps we also assume the user also passes coordinates after --gps, after reading '--gps' we take jump
		//one index we take the argument and then each iteration take the argument at index and it's next neighbor
		else if(argument == "--gps")
		{
			++i;
			argument = std::string(argv[i]);

			//We iterate until we find another argument or we are left with no more arguments
			while((argument[0]!='-')&&(argument[1]!='-')&&(i<argc))
			{
				std::vector<int> coordinates;
				
				coordinates.push_back(atoi(argv[i]));
				coordinates.push_back(atoi(argv[i+1]));

				target_coordinates.push_back(coordinates);


				i=i+2;

				//Only if the index is lesser than the argument count we try to access the next argument
				if(i<argc)
				{
					argument = std::string(argv[i]);
				}
			}
		}
		else if(argument == "--help")
		{
			printHelp();
			return 0;
		}
	}

	//Temporary printouts for debugging
	std::cout<<"seed: "<<seed<<" dimX: "<<dimX<<" dimY: "<<dimY<<" coordinates: "<<std::endl;
	for(int i=0; i<target_coordinates.size(); ++i)
	{
		std::vector<int> coord = target_coordinates[i];
		std::cout<<"set "<<i<<": ("<<coord[0]<<", "<<coord[1]<<")"<<std::endl;
	}

	return 0;
}
