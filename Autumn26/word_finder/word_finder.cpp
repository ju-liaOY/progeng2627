#include <iostream>
#include <vector>
#include <string>

void prepare_solution(const std::vector<std::string>& grid, std::vector<std::string>& solution){
    // creates a matching grid filled with #
    solution.clear(); // to avoid using old values
    
    for (int i = 0; i < grid.size(); i++){        
        std::string row(grid[i].size(), '#');
        solution.push_back(row);
    }
}

bool word_fits(int rowORcol_length, int position, const std::string& word){
    // checks if word length is shorter than remaining char to check in the row/column; if so, return true
    if (rowORcol_length - position >= word.size()){
        return true;
    }
    return false;
}

bool word_matches_ROW(const std::string& word, const std::vector<std::string>& grid, int row_position, int col_position){
    // checks if word is in the row
    
    // initialises variables for length of word, boolean flag and counter
    int word_length = word.size();
    bool flag = true;
    int i = 0;

    while ((i < word_length) && flag){ 
        if (word[i] != grid[row_position][col_position]){ // compares each letter of the word with the char in the grid
            flag = false;
        }
        i++;
        col_position++; // moves along the row until we reach the end of the word
    }

    return flag;
}

bool word_matches_COL(const std::string& word, const std::vector<std::string>& grid, int row_position, int col_position){
    // checks if word is in the column
    
    // initialises variables for length of word, boolean flag and counter
    int word_length = word.size();
    bool flag = true;
    int i = 0;

    while ((i < word_length) && flag){ 
        if (word[i] != grid[row_position][col_position]){ // compares each letter of the word with the char in the grid
            flag = false;
        }
        i++; // compares one letter at a time
        row_position++; // moves down the column until we reach the end of the word
    }

    return flag;
}

void update_solution_ROW(std::vector<std::string>& solution, const std::string& word, int row_position, int col_position){
    int i = 0; // initialises counter variable

    while (i < word.size()){
        solution[row_position][col_position] = word[i];
        i++; // changes one letter at a time
        col_position++; // moves along the row until all '#' are changed to the word letters
    }

}

void update_solution_COL(std::vector<std::string>& solution, const std::string& word, int row_position, int col_position){
    int i = 0; // initialises counter variable

    while (i < word.size()){
        solution[row_position][col_position] = word[i];
        i++; // changes one letter at a time
        row_position++; // moves down the column until all '#' are changed to the word letters
    }

}

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    prepare_solution(grid, solution); // calls function to create matching grid with #

    // calculate row & column length, assuming same length throughout grid
    int row_length = grid[0].size();
    int column_length = grid.size();

    for (int i = 0; i < words.size(); i++){
        std::string word = words[i]; // searches the grid one word at a time
        bool word_found = false;
        for (int row = 0; row < column_length; row++){ // loops through one row at a time
            for (int column = 0; column < row_length; column++){ // loops through every column in that row
                if (word_fits(row_length, column, word)){ // checks if word can fit in the row
                    if (word_matches_ROW(word, grid, row, column)){ // checks if word is in row
                        word_found = true;
                        update_solution_ROW(solution, word, row, column); // updates '#' with the word
                    }
                }
            }
        }
        
        for (int column = 0; column < row_length; column++){
            for (int row = 0; row < column_length; row++){ // loops through every row in that column
                if (word_fits(column_length, row, word)){ // checks if word can fit in the column
                    if (word_matches_COL(word, grid, row, column)){ // checks if word is in column
                        word_found = true;
                        update_solution_COL(solution, word, row, column); // updates '#' with the word
                    }
                }
            }
        }

        if (!word_found){
            not_found.push_back(word);
        }
    }
}

int main(){

    std::vector<std::string> grid = {
        "zzapplezz",
        "bzzzzzzzz",
        "ozzzzzzzz",
        "tzzzzzzzz"
    };

    std::vector<std::string> words = {"apple", "bot", "mango"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "##apple##",
        "b########",
        "o########",
        "t########"
    };

    std::vector<std::string> expected_not_found = {"mango"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}