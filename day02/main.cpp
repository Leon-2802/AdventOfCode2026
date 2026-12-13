#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>

std::string input = "goobbvvbgrgbgvgbgbgrvvvbborbooorvgobgvvvrrbvrbgoogvrggoggboogvroggvbvvgbgrbgvoovgvvrbogvbbobgovbbgbvbgovgbobbgbvgobgbgggbbbgvggbrrvboggggrrrrbvvrrgbbovgvobogboggggbogvvoovbrvbbgvoovobogovbrbrbovggrgrrvgvvbgrvrvrgrrvbrogvbrggoovobrgbvbbgbbvogbbrvvbgbbbgvggbogvobgovgorogovvgorvgbrogbrbbvoobgrovboogovbbgoggrogovgbgrbgvbgrbgovbbvvovbborboogbrvorgoogvogbbvogbvvbbbbggggbbobgvrvoorbrgvgbgbbvogrbogbovrvobvvvvbbgbvbbvogobgrobvvbgbbrbbvvbggogbbbbrrrbbvgrgbgvrbrbrorvogggogvbboggrbrovbgrbrroobooogbvgvggbovgogbggrvovrggrgogbgbovbbgbogvgbrbbvvorgboobgbvorrbvvgbobbggbgovgboogorbobogorbobovgobgbovvbobbbbvvoovvgoogbbroggvgbobbogggvgvggogrgboobvgggborvbbgvgbgoobbgborvbgvogvoobovovogbvovvoobbvvbbvvobgooobvgggovgogggvvgbbvgrrobrboovrbggobooovrogbbrvbbrbvrovgvvrggogrbbbbrbrobvovovvrovvgrgggvrogovbgggovboobgvbgvbvrvovrbgbobbvrgbvggvrvggvgvbbogoroogbvvbbgbborvgrgbbroboobobobbggvvobrggbvvorggbrbgrrgbbbrrbbgrbbvvgrvvrbbgrbrgbrbrbrbvgro";
// const std::string input = "roygbv";

// Mapping from and to indeces for the waypoint chars, required for the distance matrix
const std::map<const char, const uint8_t>
    waypointToIndex = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
const std::map<const uint8_t, const char> indexToWaypoint = {{0, 'r'}, {1, 'o'}, {2, 'y'}, {3, 'g'}, {4, 'b'}, {5, 'v'}};

// Create 2D matrix of distances from each waypoint
const std::vector<std::vector<uint8_t>> distanceMatrix = {
    {6, 1, 2, 3, 4, 5}, // r
    {5, 6, 1, 2, 3, 4}, // o
    {4, 5, 6, 1, 2, 3}, // y
    {3, 4, 5, 6, 1, 2}, // g
    {2, 3, 4, 5, 6, 1}, // b
    {1, 2, 3, 4, 5, 6}, // v
};

int countOccurences(const std::string input, const char target);
int findIndexOfVal(const std::vector<uint8_t> &vec, const uint8_t target);
int countDistanceOfProgram(const std::string input, const uint8_t start);
std::string buildMaxDistSubstring(std::string &input, const char startWaypoint, char &nextStartWaypoint);

int main()
{
    // Part One ---------------------------------------------
    // Calculate the sum of all distances from waypoint to waypoint

    // We are at a red waypoint before the program starts
    uint32_t distancesSum = countDistanceOfProgram(input, waypointToIndex.at('r'));

    std::cout << "Distance travelled: " << distancesSum << std::endl;

    // Part Two ---------------------------------------------
    // Rearrange the input string, so that it yields the maximum distance possible with the given waypoints
    std::string rearranged;

    // We are at a red waypoint before the program starts
    char nextStartWaypoint = '-';
    char startWaypoint = 'r';
    while (nextStartWaypoint != 'x')
    {
        nextStartWaypoint = 'x';
        std::string rearrangedSubstr = buildMaxDistSubstring(input, startWaypoint, nextStartWaypoint);
        if (nextStartWaypoint != 'x')
        {
            rearranged.append(rearrangedSubstr);
            startWaypoint = nextStartWaypoint;
        }
    }

    uint32_t distancesSumRearranged = countDistanceOfProgram(rearranged, waypointToIndex.at('r'));
    std::cout << "Distance travelled after rearranging: " << distancesSumRearranged << std::endl;

    return 0;
}

std::string buildMaxDistSubstring(std::string &input, const char startWaypoint, char &nextStartWaypoint)
{
    std::string substringRearranged;
    // Find waypoint with highest distance to start waypoint and put all occurences of it into the substring
    // that can be appended to the full result
    for (uint8_t i = 6; i > 0; i--)
    {
        int index = findIndexOfVal(distanceMatrix[waypointToIndex.at(startWaypoint)], i);
        if (index != -1)
        {
            const char c = indexToWaypoint.at(index);
            int occurences = countOccurences(input, c);
            if (occurences > 0)
            {
                for (int i = 0; i < occurences; i++)
                {
                    substringRearranged.push_back(c);
                }
                // Remove all occurences of the character from the input
                input.erase(std::remove(input.begin(), input.end(), c), input.end());
                if (i < 6)
                {
                    // Stop the loop when a different waypoint was added to the substring -> this is the new start waypoint
                    nextStartWaypoint = c;
                    break;
                }
            }
        }
        else
        {
            std::cerr << "Error parsing distanceMatrix" << std::endl;
        }
    }
    return substringRearranged;
}

int countDistanceOfProgram(const std::string input, const uint8_t start)
{
    int distancesSum = 0;
    // Calculate distance from start to first waypoint of program
    distancesSum += distanceMatrix[start][waypointToIndex.at(input[0])];

    for (std::string::size_type i = 0; i < input.size() - 1; ++i)
    {
        // For each char, get the index from the map and use the distance lookup matrix
        // row = current position
        // column = next waypoint
        distancesSum += distanceMatrix[waypointToIndex.at(input[i])][waypointToIndex.at(input[i + 1])];
    }

    return distancesSum;
}

int countOccurences(const std::string input, const char target)
{
    int result = 0;
    for (const char &c : input)
    {
        if (c == target)
            result++;
    }
    return result;
}

int findIndexOfVal(const std::vector<uint8_t> &vec, const uint8_t target)
{
    auto it = std::find(vec.begin(), vec.end(), target);

    if (it != vec.end())
    {
        int index = std::distance(vec.begin(), it);
        return index;
    }

    return -1;
}