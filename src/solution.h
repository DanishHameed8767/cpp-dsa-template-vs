#pragma once
#include "framework/types.h"
#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    int countConsistentStrings(string allowed, vector<string>& words) {
        int count = 0;
        for(int i = 0;i < words.size();i++) {
            bool isConsistent = true;
            for(int j = 0; j < words[i].length();j++){
                string word = words[i];
                bool isValid = false;
                for (int k = 0;k < allowed.length();k++){
                    if(allowed[k] == word[j]) {
                        isValid = true;
                    }
                }
                if(!isValid) {
                    isConsistent = false;
                    break;
                }
                
            }
            if(isConsistent) {
                count++;
            }

        }
        return count;
    }
};
