#include <iostream>
#include <cstdlib>
#include <ctime>
#include "board.cpp"
#include "words.cpp"

void clear_screen(){
	std::cout << "\033[2J\033[1;1H"; 
	return;
}

void end_session(){
	std::cout << "Thank you for playing :)" << std::endl;
	std::exit(0);
	return;
}


void game_over(std::string end_game_message){
	char restart_game_input;
	while(true){
		std::cout << end_game_message << std::endl;
		std::cout << "Would you like to play again? (Y/y or N/n)";

		std::cin >> restart_game_input;

		restart_game_input = std::tolower(restart_game_input);

		if(restart_game_input == 'y'){
			return;
		}else{
			end_session();
		}
	}
	return;
}

int main(){
	while(true){
		std::srand(std::time(nullptr));
		Words words;
		GameBoard game_board(words.selected_word);
		bool is_char_in_word;	
		bool is_game_over;
		while(true){	
			clear_screen();
			game_board.print_board();
			is_game_over = game_board.check_for_end_game(words.selected_word);
			if(is_game_over){
				game_board.reveal_word(words.selected_word);
				clear_screen();
				game_board.print_board();
				game_over(game_board.end_game_message);
				break;
			}
			char user_input = words.get_user_input(); 
			game_board.update_guessed_characters(user_input, words.selected_word);
		}
	}
	return 0;
}
