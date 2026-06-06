#pragma once

#include <vector>
#include <string>

template <typename T>
std::string vector_to_string(const std::vector<T>& vector){
        std::string output = "";
        for (int i = 0; i < vector.size(); i++){
                output += std::to_string(vector[i]);
                output += "->";
        }
        output += "NULL\n";
        return output;
}

