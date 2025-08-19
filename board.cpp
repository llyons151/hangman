#include <iostream>
#include <cctype>
#include <string>

class GameBoard{
private:
	int word_starting_pos_x = 10;
	int word_pos_y = 15;
	int guessed_word_offset = 1;
	int incorrect_guesses = 0;
	int correct_characters_guessed = 0;
	int incorrect_character_starting_x = 13;
	int incorrect_character_starting_y = 4;
public:
	std::string end_game_message;
	std::string game_board[20][20] = {
		{"███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","██ "},
		{"██ ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","┌──","───","───","───","───","───","───","┐  ","   ","   ","   "," Gu","ess","ed:","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","│  ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","═══","═══","═══","═══","═══","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"██ ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","   ","██ "},
		{"███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","███","██ "},
	};

	GameBoard(std::string selected_word){
		init_word_spaces(selected_word);
	}	

	void init_word_spaces(std::string selected_word){
		for(int i = 0; i < selected_word.length(); i++){
			game_board[word_pos_y][word_starting_pos_x + i] = " _ ";
		}
	}

	void update_guessed_characters(char guessed_character, std::string selected_word){
		bool is_char_in_word = false;

		for(int i = 0; i < selected_word.size(); i++){
			if(selected_word[i] == guessed_character){
				game_board[word_pos_y - guessed_word_offset][word_starting_pos_x + i] = std::string(" ") + guessed_character + " ";
				correct_characters_guessed += 1;
				is_char_in_word = true;
			};
		};


		if(is_char_in_word) return;

		update_incorrect_guesses(guessed_character);
		hang_the_man(incorrect_guesses);

		return;
	}

	void reveal_word(std::string selected_word){
		for(int i = 0; i < selected_word.size(); i++){
			game_board[word_pos_y - guessed_word_offset][word_starting_pos_x + i] = std::string(" ") + selected_word[i] + " ";
		}
	}

	bool check_for_end_game(std::string selected_word){
		if(correct_characters_guessed == selected_word.length()){
			end_game_message = "You Win!!!";
			return true;
		};

		if(incorrect_guesses == 6){
			end_game_message = "You Loose :(";
			return true;
		}
		return false;
	}

	void update_incorrect_guesses(char guessed_character){
		int original_starting_x = 13;
		for(int i = 0; i < incorrect_guesses; i++){

			if(incorrect_character_starting_x > 15){
				incorrect_character_starting_x = original_starting_x;
				incorrect_character_starting_y += 2;
			}
		}
		incorrect_character_starting_x += 1;
		incorrect_guesses+=1;
		game_board[incorrect_character_starting_y][incorrect_character_starting_x] = std::string(" ") + guessed_character + " ";
	}

	void print_board(){
		for(int i = 0; i < 20; i++){
			for(int j = 0; j< 20; j++){
				std::cout << game_board[i][j]; 
			}
			std::cout << std::endl;
		}
	};

	void hang_the_man(int incorrect_guesses){
		switch(incorrect_guesses){
			case 1:
				append_head();
				break;
			case 2:
				append_body();
				break;
			case 3:
				append_left_arm();
				break;
			case 4:
				append_right_arm();
				break;
			case 5:
				append_left_leg();
				break;
			case 6:
				append_right_leg();
				break;
		}
	}

	void append_head(){
		int head_location_x = 10;
		int head_location_y = 4;

		game_board[head_location_y][head_location_x] = "() ";

		return;
	}

	void append_body(){
		int body_location_x = 10;
		int body_location_y_1 = 5;
		int body_location_y_2 = 6;
		int body_location_y_3 = 7;

		game_board[body_location_y_1][body_location_x] = "|| ";
		game_board[body_location_y_2][body_location_x] = "|| ";
		game_board[body_location_y_3][body_location_x] = "|| ";

		return;
	}

	void append_left_arm(){
		int left_arm_location_x = 9;
		int left_arm_location_y = 5;

		game_board[left_arm_location_y][left_arm_location_x] = " //";

		return;
	}

	void append_right_arm(){
		int right_arm_location_x = 11;
		int right_arm_location_y = 5;

		game_board[right_arm_location_y][right_arm_location_x] = "\\  ";

		return;
	}

	void append_left_leg(){
		int left_leg_location_x = 9;
		int left_leg_location_y = 8;

		game_board[left_leg_location_y][left_leg_location_x] = " //";

		return;
	}

	void append_right_leg(){
		int right_leg_location_x = 11;
		int right_leg_location_y = 8;

		game_board[right_leg_location_y][right_leg_location_x] = "\\  ";

		return;
	}


};
