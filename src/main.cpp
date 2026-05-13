#include <iostream>
#include <string>

int nodes;
std::string type;

void get_nodes()
{
	std::cout << "nodes>";
	std::cin >> nodes;

	if (nodes <= 0)
	{
		std::cout << "Incorrect number of nodes. Possible values: 1, 2, 3, ...\n";
		exit(1);
	}
}

void get_type()
{
	std::cout << "type>";
	std::cin >> type;

	//do we allow for capital letters? 

	if (type != "matrix" && type != "list" && type != "table")
	{
		std::cout << "Incorrect type. Possible types: matrix, list, table\n";
		exit(1);
	}
}


int main(int argc, char* argv[])
{
	if(argc >= 2){
		if (std::string(argv[1]) == "--generate")
		{
			int saturation; //w procentach

			get_type();
			get_nodes();
			std::cout << "saturation>";
			std::cin >> saturation;

			if (saturation < 0 || saturation > 100)
			{
				std::cout << "Incorrect saturation. Possible values: 0-100\n";
				return 1;
			}
			if (saturation*nodes/100 < nodes-1)
			{
				std::cout << "Saturation too low. Could not generate an acyclic graph\n";
				return 1;
			}

			//graf o minimalnym nasyceniu to 1 > 2 > 3 czy 1 > 2, 1 > 3 ??

			//jest tez obcja zeby generowac jeden typ i tłumaczyć na inne

			if (type == "matrix")
			{
				int matrix[nodes][nodes]={0};

				//tu robie 1 > 2, 1 > 3	
				
				int count = 0;
				int i = 0;
				int j = 0;
				while (count < saturation*nodes/100)
				{
					matrix[i][i+j+1] = 1;
					count++;
					j++;
					if (i+j+1 >= nodes)
					{
						i++;
						j=0;
					}
				}
			}
			else if (type == "list")
			{
				//generuj liste sasiedztwa
			}
			else if (type == "table")
			{
				//generuj tablice krawedzi??? 
			}
		}
		else
		{
			if (std::string(argv[1]) == "--user-provided")
			{
				get_type();
				get_nodes();
				//pytaj urzytkownika o krawędzie
			}
			else
			{
				std::cout << "Incorrect argument. Possible arguments: \n --generate \n --user-provided\n";
				return 1;
			}
		}


	}
	else
	{
		std::cout << "No argument provided. Possible arguments: \n --generate \n --user-provided\n";
		return 1;
	}
	return 0;
}

