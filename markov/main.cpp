#include "markov.h"
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <ctime>


static bool promptInt(const std::string& prompt, const std::string& rangeMsg,
                      int minValue, int maxValue, int& out) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        std::istringstream iss(line);
        long value;
        std::string extra;
        if (!(iss >> value) || (iss >> extra)) {
            std::cout << "Error: please enter a whole number.\n";
            continue;
        }
        if (value < minValue || value > maxValue) {
            std::cout << "Error: " << rangeMsg << "\n";
            continue;
        }
        out = static_cast<int>(value);
        return true;
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    const int MAX_WORDS = 5000;
    std::string words[MAX_WORDS];
    std::string prefixes[MAX_WORDS];
    std::string suffixes[MAX_WORDS];

    std::string filename;
    std::cout << "Enter input filename: ";
    if (!std::getline(std::cin, filename)) {
        return 1;
    }

    int order = 0;
    if (!promptInt("Enter order (1, 2, or 3): ", "order must be 1, 2, or 3.",
                   1, 3, order)) {
        return 1;
    }

    int maxOut = 0;
    while (true) {
        if (!promptInt("Enter maximum number of words to generate: ",
                       "count must be between 1 and 1000000.", 1, 1000000, maxOut)) {
            return 1;
        }
        if (maxOut < order) {
            std::cout << "Error: the count must be at least the order (" << order
                      << "), since the starting prefix has " << order << " word(s).\n";
            continue;
        }
        break;
    }

    int count = readWordsFromFile(filename, words, MAX_WORDS);
    if (count == -1) {
        std::cout << "Error: could not open file \"" << filename << "\".\n";
        return 1;
    }
    if (count <= order) {
        std::cout << "Error: the file has " << count << " word(s); at least "
                  << order + 1 << " training words are needed for order " << order << ".\n";
        return 1;
    }
    if (count == MAX_WORDS) {
        std::cout << "Note: at most " << MAX_WORDS
                  << " input words were used; any additional words were ignored.\n";
    }

    int chainSize = buildMarkovChain(words, count, order, prefixes, suffixes, MAX_WORDS);
    if (chainSize <= 0) {
        std::cout << "Error: could not build a Markov chain from this input.\n";
        return 1;
    }

    std::string output = generateText(prefixes, suffixes, chainSize, order, maxOut);

    std::istringstream counter(output);
    std::string w, lastWords[3];
    int generated = 0;
    while (counter >> w) {
        lastWords[0] = lastWords[1];
        lastWords[1] = lastWords[2];
        lastWords[2] = w;
        generated++;
    }

    std::cout << output << "\n";
    std::cout << "Generated " << generated << " of at most " << maxOut << " words.";
    if (generated < maxOut) {
        std::string last = joinWords(lastWords, 3 - order, order);
        std::cout << " Stopped early: no successor for \"" << last << "\".";
    }
    std::cout << "\n";
    return 0;
}