#include <iostream>
#include <string>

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
	std::cout << " −−numStopSigns <n> Number of stop signs (default: 2) " << stD::endl;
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
	
	for(int i=1; i<argc; ++i)
	{

		std::string argument = std::to_string(argv[i]);

		if()
	}

	return 0;
}
