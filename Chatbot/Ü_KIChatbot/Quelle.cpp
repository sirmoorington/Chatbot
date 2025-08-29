#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include <vector>
#include <sstream>

class AIChatbot {
private:
    std::unordered_map<std::string, std::string> knowledgeBase;

public:
    AIChatbot() {
        loadKnowledge("E:/C++/Ü_KIChatbot/knowledge.txt"); 
    }

    void loadKnowledge(const std::string& filename) {
        std::ifstream file(filename);
        if (!file) {
            std::cerr << "Fehler: Datei konnte nicht geöffnet werden.\n";
            return;
        }
        std::string line;
        while (std::getline(file, line)) {
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                knowledgeBase[key] = value;
            }
        }
        file.close();
    }

    int wordMatchScore(const std::string& input, const std::string& key) {
        std::istringstream iss(input);
        std::vector<std::string> words;
        std::string word;
        while (iss >> word) {
            words.push_back(word);
        }

        int score = 0;
        for (const auto& w : words) {
            if (key.find(w) != std::string::npos) {
                score++;
            }
        }
        return score;
    }

    std::string getBestResponse(const std::string& input) {
        std::string bestMatch;
        int highestScore = 0;

        for (const auto& pair : knowledgeBase) {
            int score = wordMatchScore(input, pair.first);
            if (score > highestScore) {
                highestScore = score;
                bestMatch = pair.second;
            }
        }

        return highestScore > 0 ? bestMatch : "Das verstehe ich nicht.";
    }

    void chat() {
        std::string input;
        std::cout << "Chatbot gestartet! (Tippe 'exit' zum Beenden)\n";
        while (true) {
            std::cout << "Du: ";
            std::getline(std::cin, input);
            if (input == "exit") break;
            std::cout << "Bot: " << getBestResponse(input) << "\n";
        }
    }
};

int main() {
    AIChatbot bot;
    bot.chat();
    return 0;
}
