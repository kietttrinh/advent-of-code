#include <iostream>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <fstream>
#include <unordered_map>

int color_to_idx(char c)
{
    switch (c)
    {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return 0;
    }
}

std::string read_file(const std::string& filename)
{
    std::ifstream input(filename);

    if (!input.is_open())
    {
        std::cerr << "Error!";
        return "";
    }

    std::string str;
    while(std::getline(input, str));
    
    input.close();

    return str;
}


void part_one(const std::string& str)
{
    int curr = 0;
    long long total_distance = 0;

    for (char c : str)
    {
        int next = color_to_idx(c);
        int dist = (next - curr - 1 + 6) % 6 + 1; 
        curr = next;
        total_distance += dist;
    }

    std::cout << "Distance = " << total_distance << "\n";
}

void part_two(const std::string& str)
{
    std::unordered_map<int, int> freq;

    for (char c : str)
        freq[color_to_idx(c)]++;
    
    int curr = 0;
    long long total_distance = 0;

    for (char temp : str) // iterate str length
    {
        for (int i = 6; i > 0; --i) 
        {
            int target = (curr + i) % 6;
            if(freq[target] > 0) 
            {
                total_distance += i;
                freq[target]--;
                curr = target;
                break; // break when find best
            }
        }
    }   
    
    std::cout << "Distance = " << total_distance << "\n";
}

int main()
{
    std::ios_base::sync_with_stdio(0);
    std::cin.tie(0);
    std::cout.tie(0);

    std::string filename = "input.txt";
    std::string str = read_file(filename);  
    std::string temp_str = "roygbvroygbvroygbv";

    part_one(str);
    part_two(str);

    return 0;
}