#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <queue>
#include <fstream>
#include <cmath>

int nodes;

std::vector<std::vector<int>> adjacencyMatrix;
std::vector<std::vector<int>> adjacencyList;
std::vector<std::pair<int,int>> edgeTable;

void addEdge(int from, int to)
{
    adjacencyMatrix[from][to] = 1;

    adjacencyList[from].push_back(to);

    edgeTable.push_back({from, to});
}


//PRINT

//MATRIX
void printMatrix() 
{
	std::cout << "    |";
	for (int i = 0; i < nodes; i++)
	{
		std::cout << std::setw(3) << i+1;
	}
	std::cout << std::endl << "---+";
	for (int i = 0; i < nodes; i++)
	{
		std::cout << "---";
	}
    std::cout << std::endl;
    for (int i = 0; i < nodes; i++) 
	{
        for (int j = 0; j < nodes; j++) 
		{
			if (j == 0)
				std::cout << std::setw(2) << i+1 << " |";
            std::cout << std::setw(3) << adjacencyMatrix[i][j];
        }

        std::cout << std::endl;
    }
}

//LIST
void printList()
{
    for (int i = 0; i < nodes; i++)
    {
        std::cout << i + 1 << ": ";
        for (int neighbor : adjacencyList[i])
        {
            std::cout << neighbor + 1 << " ";
        }
        std::cout << std::endl;
    }
}

//TABLE
void printTable()
{
    for (auto edge : edgeTable)
    {
        std::cout << edge.first + 1
                  << " -> "
                  << edge.second + 1
                  << std::endl;
    }
}


//EXPORT
void exportTikZ()
{
    const double PI = 3.14159;
    double radius = 3.0;

    std::cout << "\\begin{tikzpicture}[>=stealth, every node/.style={circle, draw}]\n";

    // Wierzchołki na okręgu
    for (int i = 0; i < nodes; i++)
    {
        double angle = 2 * PI * i / nodes;

        double x = radius * cos(angle);
        double y = radius * sin(angle);

        std::cout << "\\node (" << i + 1 << ") at ("
                  << std::fixed << std::setprecision(2)
                  << x << "," << y << ") {" << i + 1 << "};\n";
    }

    // Krawędzie
    for (auto edge : edgeTable)
    {
        std::cout << "\\draw[->] ("
                  << edge.first + 1
                  << ") -- ("
                  << edge.second + 1
                  << ");\n";
    }

    std::cout << "\\end{tikzpicture}\n";
}


//NEIGHBORS
std::vector<int> getNeighborsMatrix(int v)
{
    std::vector<int> neighbors;

    for (int i = 0; i < nodes; i++)
    {
        if (adjacencyMatrix[v][i] == 1)
        {
            neighbors.push_back(i);
        }
    }

    return neighbors;
}

std::vector<int> getNeighborsList(int v)
{
    return adjacencyList[v];
}

std::vector<int> getNeighborsTable(int v)
{
    std::vector<int> neighbors;

    for (auto edge : edgeTable)
    {
        if (edge.first == v)
        {
            neighbors.push_back(edge.second);
        }
    }

    return neighbors;
}


//FIND
bool find(int from, int to, std::vector<int> (*getNeighbors)(int))
{
    std::vector<bool> visited(nodes, false);
    std::queue<int> q;

    visited[from] = true;
    q.push(from);

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        if (v == to)
        {
            return true;
        }

        for (int neighbor : getNeighbors(v))
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;

                q.push(neighbor);
            }
        }
    }

    return false;
}


// BFS
void BFS(std::vector<int> (*getNeighbors)(int))
{
    std::vector<bool> visited(nodes, false);
    std::queue<int> q;
    visited[0] = true;
    q.push(0);

    while (!q.empty())
    {
        int v = q.front();
        q.pop();
        std::cout << v + 1 << " ";
        for (int neighbor : getNeighbors(v))
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    std::cout << std::endl;
}


//DFS
void DFSrecursive(int v, std::vector<bool>& visited, std::vector<int> (*getNeighbors)(int))
{
    visited[v] = true;

    std::cout << v + 1 << " ";

    for (int neighbor : getNeighbors(v))
    {
        if (!visited[neighbor])
        {
            DFSrecursive(
                neighbor,
                visited,
                getNeighbors
            );
        }
    }
}

void DFS(std::vector<int> (*getNeighbors)(int))
{
    std::vector<bool> visited(nodes, false);

    std::cout << "DFS: ";

    DFSrecursive(0, visited, getNeighbors);

    std::cout << std::endl;
}


// TOPOLOGICAL SORT ALGORITHMS

// Kahn's Algorithm (BFS-based)
void kahn(std::vector<int> (*getNeighbors)(int))
{
    std::vector<int> inDegree(nodes, 0);
    for (int i = 0; i < nodes; ++i)
    {
        for (int neighbor : getNeighbors(i))
        {
            inDegree[neighbor]++;
        }
    }

    std::queue<int> q;
    for (int i = 0; i < nodes; ++i)
    {
        if (inDegree[i] == 0)
        {
            q.push(i);
        }
    }

    std::vector<int> result;
    while (!q.empty())
    {
        int n = q.front();
        q.pop();
        result.push_back(n);

        for (int neighbour : getNeighbors(n))
        {
            inDegree[neighbour]--; 
            if (inDegree[neighbour] == 0)
            {
                q.push(neighbour);
            }
        }
    }

    if (result.size() != nodes) 
    {
        std::cout << "Graph has at least one cycle\n";
    }
    else
    {
        for (int node : result)
        {
            std::cout << node + 1 << " ";
        }
        std::cout << std::endl;
    }
}

// Tarjan's Algorithm (DFS-based)
bool tarjanVisit(int n, std::vector<int>& marks, std::vector<int>& result, std::vector<int> (*getNeighbors)(int))
{
    if (marks[n] == 2) return true;  
    if (marks[n] == 1) return false; 

    marks[n] = 1; 

    for (int m : getNeighbors(n))
    {
        if (!tarjanVisit(m, marks, result, getNeighbors))
        {
            return false;
        }
    }

    marks[n] = 2;
    result.push_back(n); 
    return true;
}

void tarjan(std::vector<int> (*getNeighbors)(int))
{
    std::vector<int> marks(nodes, 0);
    std::vector<int> result; 
    bool success = true;

    for (int i = 0; i < nodes; ++i)
    {
        if (marks[i] == 0) 
        {
            if (!tarjanVisit(i, marks, result, getNeighbors))
            {
                success = false;
                break;
            }
        }
    }

    if (!success)
    {
        std::cout << "Graph has at least one cycle\n";
    }
    else
    {
        for (auto it = result.rbegin(); it != result.rend(); ++it)
        {
            std::cout << *it + 1 << " ";
        }
        std::cout << std::endl;
    }
}

int main(int argc, char* argv[])
{
	if (argc != 2) 
	{
        std::cout << "1 Argument expected. Possible arguments: \n --generate \n --user-provided\n";
        return 1;
    }
	if (std::string(argv[1]) != "--generate" && std::string(argv[1]) != "--user-provided")
	{
		std::cout << "Incorrect argument. Possible arguments: \n --generate \n --user-provided\n";
		return 1;
	}
 
	std::string type;

	std::cout << "type> ";
	std::cin >> type;
	if (type != "matrix" && type != "list" && type != "table")
	{
		std::cout << "Incorrect type. Possible types: matrix, list, table\n";
		return 1;
	}

	std::cout << "nodes> ";
    std::cin >> nodes;
	if (nodes <= 0)
	{
		std::cout << "Incorrect number of nodes. Possible values: 1, 2, 3, ...\n";
		return 1;
	}

	adjacencyMatrix.resize(nodes, std::vector<int>(nodes, 0));
    adjacencyList.resize(nodes);

	if (std::string(argv[1]) == "--generate") 
	{
        int saturation;

        std::cout << "Saturation> ";
        std::cin >> saturation;
		if (saturation*nodes*(nodes-1)/200 < nodes-1)
			{
				std::cout << "Saturation too low. Could not generate an acyclic graph\n";
				return 1;
			}
		
		int count = 0;
		int i = 0;
		int j = 0;
		while (count < saturation*nodes*(nodes-1)/200)
		{
			addEdge(i, i+j +1);
			count++;
			j++;
			if (i+j+1 >= nodes)
			{
				i++;
				j=0;
			}
			//idk if needed 
			if (i >= nodes - 1)
        	{
            	break;
        	}
		}
    }
	else if (std::string(argv[1]) == "--user-provided") 
	{
		std::cin.ignore();
		std::string str;
		for (int i = 0; i < nodes; i++)
		{
			std::cout << i + 1 << "> ";
			std::getline(std::cin, str);

			std::stringstream ss(str);
			std::string token; 
			while (ss >> token)
			{
				int to = std::stoi(token) - 1;

				if (to >= 0 && to < nodes)
				{
					addEdge(i, to);
				}
			}
		}
    }
 
	std::vector<int> (*getNeighbors)(int);

    if (type == "matrix")
    {
        getNeighbors = getNeighborsMatrix;
    }
    else if (type == "list")
    {
        getNeighbors = getNeighborsList;
    }
    else
    { 
        getNeighbors = getNeighborsTable;
    }

	std::string action="";
	while (true)
	{
		std::cout << "action> ";
		std::cin >> action;
	
		if (action == "Exit" || action == "exit")
		{
			break;
		}
		else if (action == "Help" || action == "help")
		{
			std::cout << "Help\t\tShow this message\nPrint\t\tPrint the graph in chosen representation\nExit\t\tExits the program\nExport\t\tExports the graph into tikzpicture\nFind\t\tFind if there is an edge between two nodes\nBFS\t\tBreath-first search\nDFS\t\tDepth-first search\nTopological sort\tTopological sort of the graph\n";
		}
		else if (action == "print" || action == "Print")
		{
			if (type == "matrix") 
				printMatrix();
			else if (type == "list") 
				printList();
			else if (type == "table") 
				printTable();
		}
		else if (action == "Export" || action == "export")
		{
			exportTikZ();
		}
		else if (action == "find" || action == "Find")
		{
			int from;
			int to;

			std::cout << "from> ";
			std::cin >> from;
			std::cout << "to> ";
			std::cin >> to;

			from--;
			to--;

			if (from < 0 || from >= nodes || to < 0 || to >= nodes)
			{
				std::cout << "Invalid node.\n";
				continue;
			}

			bool found = find(from, to, getNeighbors);

			if (found)
				std::cout << "True: edge (" << from + 1 << "," << to + 1 << ") exists in the Graph!\n";
			else
				std::cout << "False: edge (" << from + 1 << "," << to + 1 << ") does not exist in the Graph!\n";
		}
		else if (action == "BFS" || action == "bfs")
		{
			BFS(getNeighbors);
		}
		else if (action == "DFS" || action == "dfs")
		{
			DFS(getNeighbors);
		}
		else if (action == "kahn" || action == "Kahn")
		{
			kahn(getNeighbors);
		}	
		else if (action == "tarjan" || action == "Tarjan")
		{
			tarjan(getNeighbors);
		}
		else
		{
			std::cout << "Unknown action.\n";
		}
	}
	return 0;
}
