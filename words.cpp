#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cctype>

class Words{
private:
	std::vector<std::string> words;

	void read_words(std::vector<std::string>& words){
		std::ifstream inFile("wordbank.txt");
		if(!inFile.is_open()){
			std::cout << "Error Opening File" << std::endl;
			return;
		}
		std::string word;
		while(inFile >> word){
			words.push_back(word);
		};
	};

public:
	std::string selected_word;
	std::vector<char> guessed_characters;
	Words(){
		read_words(words);		
		generate_selected_word(selected_word);	
	};

	void print_words(){
		for(int i = 0; i < words.size(); i++){
			std::cout << words[i] << std::endl;
		};
		return;
	};

	void generate_selected_word(std::string& selected_word){
		int random_number_index = (rand() % words.size());
		selected_word = words[random_number_index];
		return;
	}

	char get_user_input(){
		while(true){
			char selected_character;
			bool already_selected = false;

			std::cout << "Enter a character: ";
			std::cin >> selected_character;

			selected_character = std::tolower(selected_character);

			if(!std::isalpha(selected_character)){
				std::cout << "Invalid Character" << std::endl;
				continue;
			}

			for(char c : guessed_characters){
				if(c == selected_character){
					already_selected = true;
					break;
				};
			};	

			if(already_selected){
				std::cout << "Character Already Selected" << std::endl;
				continue;
			}

			if(std::isalpha(selected_character)){
				guessed_characters.push_back(selected_character);
				return selected_character;
			};	
		};
	};

	bool is_char_in_word(char user_input){
		if(selected_word.find(user_input) != std::string::npos){
			return true;
		}else{
			return false;
		}
	}
};
