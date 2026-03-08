#include <iostream>
#include <vector>
#include <ctime>
#include <string>
#include <fstream>
#include <cstdlib>
using namespace std;

struct Player {
    string name;
    int timeTaken; // In seconds
};

void sortLeaderboard(vector<Player>& leaderboard) {
    int n = leaderboard.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Sort in ascending order (lowest time first)
            if (leaderboard[j].timeTaken > leaderboard[j+1].timeTaken) {
                Player temp = leaderboard[j];
                leaderboard[j] = leaderboard[j+1];
                leaderboard[j+1] = temp;
            }
        }
    }
}
void loadLeaderboard(vector<Player>& leaderboard) {
    ifstream inFile("leaderboard.txt");
    if (inFile.is_open()) {
        Player p;
        while (inFile >> p.name >> p.timeTaken) {
            leaderboard.push_back(p);
        }
        inFile.close();
    }
}

void saveLeaderboard(vector<Player>& leaderboard) {
    ofstream outFile("leaderboard.txt");
    if (outFile.is_open()) {
        for (int i = 0; i < leaderboard.size(); i++) {
            outFile << leaderboard[i].name << " " << leaderboard[i].timeTaken << "\n";
        }
        outFile.close();
    }
}
class Move{
private:
    int row,col,oldVal, newVal;
    Move* prev;
    Move* next;
public:
    Move(int r, int c, int oV, int nV) {
        row = r;
        col = c;
        oldVal = oV;
        newVal = nV;
        prev = NULL;
        next = NULL;
    }
    int getRow() { return row; }
    int getCol() { return col; }
    int getOldVal() { return oldVal; } // Getter for old
    int getNewVal() { return newVal; } // Getter for new
    friend class HistoryManager;
};

class HistoryManager{
private:
    Move* current;
    Move* head;
public:
    HistoryManager(){
        current = NULL;
    }
    void recordMove(int r,int c,int oldVal, int newVal){
        Move* newMove = new Move(r, c, oldVal, newVal);
        if(current!=NULL){
            current->next = newMove;
            newMove->prev = current;
        }
        else{
            head = newMove;
        }
        current = newMove;
    }
    Move* undo() {
        if (current == NULL) return NULL;
        Move* temp = current;
        current = current->prev;
        return temp;
    }
    Move* redo() {
        // We undid all the way to the beginning
        if (current == NULL) {
            if (head == NULL) return NULL;
            current = head; 
            return current;
        }
        
        // We are in the middle of the list
        if (current->next == NULL) return NULL;
        
        current = current->next;
        return current;
    }
};

bool isBoardFull(vector<vector<int>>& board) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) return false;
        }
    }
    return true;
}
bool isSafe(vector<vector<int>>board,int row, int col, int val){
    for(int i=0;i<9;i++){
        if(board[row][i]==val){
            return false;
        }
    }
    for(int i=0;i<9;i++){
        if(board[i][col]==val){
            return false;
        }
    }
    int grid_startrow = row - row%3;
    int grid_startcol= col - col%3;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i+grid_startrow][j+grid_startcol]==val){
                return false;
            }
        }
    }
    return true;
}
void printboard(vector<vector<int>>board){
    cout<<"- -- -- -- -- -- -- -- --\n";
    for(int i=0;i<9;i++){
        cout<<"| ";
        for(int j=0;j<9;j++){
            cout<<board[i][j]<<" ";
            if((j+1)%3==0){
                cout<<"| ";
            }
        }
        cout<<"\n";
        if((i+1)%3==0){
            cout<<"- -- -- -- -- -- -- -- --\n";
        }
    }
}
bool solve(vector<vector<int>>& board){
    for(int i=0;i<9;i++){
        for (int j=0; j<9; j++) {
            if(board[i][j]==0){
                for (int val=1; val<=9; val++) {
                    if(isSafe(board,i,j,val)){
                        board[i][j]=val;
                        if(solve(board)){
                            return true;
                        }
                        board[i][j]=0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}
void generateBoard(vector<vector<int>>& board, vector<vector<int>>& solvedBoard, int difficulty) {
    board = solvedBoard; 
    int cellsToRemove = 0;
    if (difficulty == 1) cellsToRemove = 20;
    else if (difficulty == 2) cellsToRemove = 40;
    else if (difficulty == 3) cellsToRemove = 60;

    int count = 0;
    while (count < cellsToRemove) {
        int r = rand() % 9; // Pick a random row (0-8)
        int c = rand() % 9; // Pick a random col (0-8)
        if (board[r][c] != 0) {
            board[r][c] = 0;
            count++;
        }
    }
}
int main(){
    srand(time(0)); 
    vector<vector<int>> board(9, vector<int>(9, 0)); 
    vector<vector<int>> solvedBoard = {
        {5, 3, 4, 6, 7, 8, 9, 1, 2},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}
    };
    cout << "Welcome to Sudoku!\n";
    cout << "1. Easy\n2. Medium\n3. Hard\n";
    cout << "Select Difficulty: ";
    int difficulty;
    cin >> difficulty;
    
    // Fallback if they type a weird number
    if(difficulty < 1 || difficulty > 3) difficulty = 2; 

    // Generate the board based on their choice
    generateBoard(board, solvedBoard, difficulty);
    vector<vector<bool>>isFixed(9,vector<bool>(9,false));
    for (int i=0; i<9; i++) {
        for (int j=0; j<9; j++) {
            if(board[i][j]!=0){
                isFixed[i][j]=true;
            }
        }
    }
    HistoryManager history;
    vector<Player> leaderboard;
    loadLeaderboard(leaderboard);
    cout << "\n--- GAME START ---" << endl;
    time_t startTime = time(0);
    int row,col,val;
    int hintsLeft = 5;
    while(true){
        printboard(board);
        if (isBoardFull(board)) {
            time_t endTime = time(0);
            int totalSeconds = (endTime - startTime)+((5-hintsLeft)*120);
            
            cout << "\n🎉 CONGRATULATIONS! You solved the Sudoku! 🎉\n";
            cout << "Time taken: " << totalSeconds << " seconds.\n";
            
            // Ask for name
            Player p;
            cout << "Enter your name for the Leaderboard: ";
            cin >> p.name;
            p.timeTaken = totalSeconds;
            
            bool playerExists = false;
            for (int i = 0; i < leaderboard.size(); i++) {
                if (leaderboard[i].name == p.name) {
                    playerExists = true;
                    if (p.timeTaken < leaderboard[i].timeTaken) {
                        leaderboard[i].timeTaken = p.timeTaken;
                        cout << "\n🌟 NEW PERSONAL BEST! Leaderboard updated. 🌟\n";
                    } else {
                        cout << "\nGood job! But your previous best of " << leaderboard[i].timeTaken << "s is still faster.\n";
                    }
                    break;
                }
            }
            if (!playerExists) {
                leaderboard.push_back(p);
            }
            
            // SORT THE LEADERBOARD
            sortLeaderboard(leaderboard);
            saveLeaderboard(leaderboard);
            // PRINT LEADERBOARD
            cout << "\n--- LEADERBOARD ---\n";
            for(int i = 0; i < leaderboard.size(); i++) {
                cout << i + 1 << ". " << leaderboard[i].name << " - " << leaderboard[i].timeTaken << "s\n";
            }
            break; // End the game loop
        }
        cout << "\nCommands: Row Col Val | 77 (Hint) | 88 (Undo) | 99 (Redo) | 0 (Exit)\n";
        cout << "Hints Left: " << hintsLeft << "\n";
        cout << "Enter command: ";
        cin >> row;
        if(row==0) break;
        
        // UNDO
        if(row == 88) {
            Move* m = history.undo();
            if(m != NULL) {
                board[m->getRow()][m->getCol()] = m->getOldVal(); // Reset the cell to empty
                cout << "Undo successful!\n";
            } else {
                cout << "Nothing to undo!\n";
            }
            continue; // Skip the rest and show board again
        }
        // Redo
        if(row == 99) {
            Move* m = history.redo();
            if(m != NULL) {
                board[m->getRow()][m->getCol()] = m->getNewVal(); // Restore the value
                cout << "Redo successful!\n";
            } else {
                cout << "Nothing to redo!\n";
            }
            continue;
        }
        if(row == 77) {
            if (hintsLeft > 0) {
                bool foundEmpty = false;
                // Search for the first empty cell (Linear Search in 2d vector)
                for (int r = 0; r < 9; r++) {
                    for (int c = 0; c < 9; c++) {
                        if (board[r][c] == 0) {
                            int correctVal = solvedBoard[r][c];
                            board[r][c] = correctVal;
                            history.recordMove(r, c, 0, correctVal); 
                            hintsLeft--;
                            
                            cout << "🌟 Hint applied at Row " << r + 1 << ", Col " << c + 1 
                                 << ". The number is " << correctVal << ".\n";
                                 
                            foundEmpty = true;
                            break; // Stop searching columns
                        }
                    }
                    if (foundEmpty) break; // Stop searching rows
                }
                
                if (!foundEmpty) {
                    cout << "The board is already full!\n";
                }
                
            } 
            else{
                cout << "You are out of hints!\n";
            }
            continue;
        }
        cin>>col>>val;
        row--;
        col--;
        if(row<0 || row>8 || col<0 || col>8){
            cout<<"Invalid Coordinates! Try again.\n";
        }
        else if(isFixed[row][col]){
            cout<<"Error: This is a pre-filled number and cannot be changed!\n";
        }
        else if(!isSafe(board,row,col,val)){
            cout<<"Warning: Incorrect Move! This number breaks Sudoku rules.\n";
        }
        else{
            int previousValue = board[row][col];
            board[row][col]=val;
            history.recordMove(row, col, previousValue, val);
            cout<<"Move accepted!\n";
        }
    }
    return 0;
}