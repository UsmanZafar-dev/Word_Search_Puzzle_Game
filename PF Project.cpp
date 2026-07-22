#include<iostream>
#include<fstream>
using namespace std;
char menu() {
	char temp;
	cout << "Press n for new game" << endl << "Press l for level selection" << endl << "Press e for exit" << endl << "Press h for high score" << endl;
	cin >> temp;
	return temp;
}
void new_player(char* name);
void read_board(char** board, int size);
void display_board(char** board, int size);
bool pause_checker();
int word_input(char* word);
bool word_checker(char* word, int length);
int level_finder();
bool easy(char** board, int length, char* word, int size);
bool forward_row(char** board, int length, char* word, int size);
bool forward_col(char** board, int length, char* word, int size);
bool backward_row(char** board, int length, char* word, int size);
bool backward_col(char** board, int length, char* word, int size);
bool dia_forward(char** board, int length, char* word, int size);
bool dia_backward(char** board, int length, char* word, int size);
bool dia_forward_reverse(char** board, int length, char* word, int size);
bool dia_backward_reverse(char** board, int length, char* word, int size);
void Game_pause(char* name, int score, int lifes);
bool game_resume(char* name, int& score, int& lifes);
void solves_word(char* word);
void game_play(char** board, int size, char* word, char* name, int score, int lifes, int lvl);
bool intermediate(char** board, int length, char* word, int size);
void highrecode(int score);
void high_read();
int max_finder(int* arr, int size);
bool hard(char** board, int length, char* word, int size);
int main() {
	char name[20] = {};
	bool flag = true;
	int size = 15;
	int score = 0, lifes = 3;
	char temp;
	int lvl;

	char word[20] = {};
	char** board = new char*[size];
	for (int i = 0; i < size; i++)
	{
		board[i] = new char[size];
	}
	do {

		flag = true;
		temp = menu();
		if (temp == 'n' || temp == 'N')
		{
			new_player(name);
			cout << "Please select Game Level!" << endl;
			lvl = level_finder();
			game_play(board, size, word, name, score, lifes, lvl);
		}
		else if (temp == 'r' || temp == 'R') {
			bool tt = game_resume(name, score, lifes);
			if (tt == true)
			{
				cout << "YOUR PREVIOUS SCORE: " << score << "      " << "YOUR REMAINING LIFES: " << lifes << endl;
				int lvl = level_finder();
				game_play(board, size, word, name, score, lifes, lvl);
			}
			else {
				cout << "NO ANY GAME PAUSED! PLEASE CREATE NEW GAME." << endl;
			}

		}
		else if (temp == 'L' || temp == 'l') {
			lvl = level_finder();
			game_play(board, size, word, name, score, lifes, lvl);
		}
		else if (temp == 'h' || temp == 'H') {
			high_read();
			cout << endl;
		}
		else if (temp == 'e' || temp == 'E') {
			break;
		}
		else {
			cout << "Wrong input!" << endl;
			flag = false;
		}
	} while (flag == false);
}

void new_player(char* name)
{
	cout << "Enter your name: ";
	cin >> name;
	ofstream file("solves.txt");
	file.close();
}

void read_board(char** board, int size)
{
	ifstream file("board.txt");
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++) {
			file >> board[i][j];
		}

	}
	file.close();
}

void display_board(char** board, int size)
{
	cout << "Wrord Search Puzzle Board!" << endl;
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++) {
			cout << board[i][j] << " ";
		}
		cout << endl;
	}
}

bool pause_checker()
{
	bool flag;
	char temp;
	cout << "Press P for pause game." << endl << "Press c for continue game." << endl;
	cin >> temp;
	if (temp == 'P' || temp == 'p')
	{
		flag = true;
	}
	else {
		flag = false;
	}
	return flag;
}

int word_input(char* word)
{
	cout << "Enter  word:" << endl;
	cin >> word;
	int i = 0;
	for (; word[i] != '\0'; i++);
	return i;
}

bool word_checker(char* word, int length)
{
	bool flag = false, flag2 = false;
	char temp[15] = {};
	char temp2[15] = {};
	ifstream solve("solves.txt");
	ifstream  file("this.txt");
	while (!file.eof())
	{

		file >> temp;
		int i = 0;
		for (; temp[i] != '\0'; i++);
		if (length == i)
		{
			for (int k = 0; k < length; k++) {
				if (temp[k] != word[k])
				{

					break;
				}
				else {
					flag = true;
				}
			}

		}
	}
	file.close();
	while (!solve.eof())
	{

		solve >> temp2;
		int i = 0;
		for (; temp2[i] != '\0'; i++);
		if (length == i)
		{
			for (int k = 0; k < length; k++) {
				if (temp2[k] != word[k])
				{
					break;
				}
				else {
					flag2 = true;
				}
			}

		}
	}
	if (flag != true)
	{
		cout << "Enter the Right word. This word is not in dictionary" << endl;
	}
	else {
		if (flag == true && flag2 == true) {
			cout << "THIS WORD is ALREADY SOLVED!" << endl;
			flag = false;
		}
	}


	file.close();
	solve.close();
	return flag;
}

int level_finder()
{
	int temp = 0;
	bool flag = true;
	do
	{
		flag = true;
		cout << "Press 1 for easy" << endl << "Press 2 for medium" << endl << "Press 3 for difficult" << endl;
		cin >> temp;
		if (temp >= 1 && temp <= 3)
		{
			break;
		}
		else {
			cout << "wrong input! Please select 1 to 3." << endl;
			flag = false;
		}

	} while (flag == false);

	return temp;
}

bool easy(char** board, int length, char* word, int size)
{
	bool flag = false;

	if (forward_row(board, length, word, size) == true)
	{
		flag = true;
	}
	else {
		if (forward_col(board, length, word, size) == true)
		{
			flag = true;
		}
		else {
			flag = false;
		}
	}
	return flag;
}

bool forward_row(char** board, int length, char* word, int size)
{

	bool flag = false;
	for (int i = 0; i < size; i++)
	{
		for (int j = 0, l = 0; j < size; j++) {

			if (board[i][j] == word[l])
			{
				flag = false;
				for (int c = j + 1; l < length; c++)
				{
					l++;
					if (board[i][c] == word[l])
					{
						if (l == length - 1) {
							flag = true;
							break;
						}

					}
					else {
						break;
					}


				}


			}
			if (flag == true)
			{
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	return flag;
}

bool forward_col(char** board, int length, char* word, int size)
{
	bool flag = false;
	for (int i = 0; i < size; i++)
	{
		for (int j = 0, l = 0; j < size; j++) {

			if (board[j][i] == word[l])
			{
				flag = false;
				for (int c = j + 1; l < length; c++)
				{
					l++;
					if (board[c][i] == word[l])
					{
						if (l == length - 1) {
							flag = true;
							break;
						}

					}
					else {
						break;
					}


				}


			}
			if (flag == true)
			{
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	return flag;
}

bool backward_row(char** board, int length, char* word, int size)
{

	bool flag = false;
	for (int i = size - 1; i >= 0; i--)
	{
		for (int j = size - 1, l = 0; j >= 0; j--) {

			if (board[i][j] == word[l])
			{
				flag = false;
				for (int c = j - 1; l < length; c--)
				{
					l++;
					if (board[i][c] == word[l])
					{
						if (l == length - 1) {
							flag = true;
							break;
						}

					}
					else {
						break;
					}


				}


			}
			if (flag == true)
			{
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	return flag;
}

bool backward_col(char** board, int length, char* word, int size)
{
	bool flag = false;
	for (int i = size - 1; i >= 0; i--)
	{
		for (int j = size - 1, l = 0; j >= 0; j--) {

			if (board[j][i] == word[l])
			{
				flag = false;
				for (int c = j - 1; l < length; c--)
				{
					l++;
					if (board[c][i] == word[l])
					{
						if (l == length - 1) {
							flag = true;
							break;
						}

					}
					else {
						break;
					}


				}


			}
			if (flag == true)
			{
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	return flag;
}

bool dia_forward(char** board, int length, char* word, int size)
{

	bool flag = false;
	for (int i = 0; i < size; i++)
	{
		for (int j = 0, l = 0, n = i; j < size - 1; j++, n++) {

			if (board[j][n] == word[l])
			{
				flag = false;
				for (int c = j + 1, k = n + 1; l < length; c++, k++)
				{
					l++;
					if (board[c][k] == word[l])
					{
						if (l == length - 1) {
							flag = true;
							break;
						}

					}
					else {
						break;
					}


				}


			}
			if (flag == true)
			{
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	if (flag != true)
	{
		bool flag = false;
		for (int i = 0; i < size; i++)
		{
			for (int j = 0, l = 0, n = i; j < size - 1; j++, n++) {

				if (board[n][j] == word[l])
				{
					flag = false;
					for (int c = n + 1, k = j + 1; l < length; c++, k++)
					{
						l++;
						if (board[c][k] == word[l])
						{
							if (l == length - 1) {
								flag = true;
								break;
							}

						}
						else {
							break;
						}


					}


				}
				if (flag == true)
				{
					break;
				}
			}
			if (flag == true)
			{
				break;
			}
		}
	}
	return flag;
}

bool dia_backward(char** board, int length, char* word, int size)
{

	bool flag = false;
	for (int i = 0; i < size; i++)
	{
		for (int j = size - 1, n = (size - 1) - i, l = 0; j >= 0 + i; j--, n--) {

			if (board[n][j] == word[l])
			{
				flag = false;
				for (int c = j - 1, k = n - 1; l < length; c--, k--)
				{
					l++;
					if (board[k][c] == word[l])
					{
						if (l == length - 1) {
							flag = true;
							break;
						}

					}
					else {
						break;
					}


				}


			}
			if (flag == true)
			{
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	if (flag != true)
	{

		bool flag = false;
		for (int i = 0; i < size; i++)
		{
			for (int j = size - 1, n = (size - 1) - i, l = 0; j >= 0 + i; j--, n--) {

				if (board[j][n] == word[l])
				{
					flag = false;
					for (int c = j - 1, k = n - 1; l < length; c--, k--)
					{
						l++;
						if (board[c][k] == word[l])
						{
							if (l == length - 1) {
								flag = true;
								break;
							}

						}
						else {
							break;
						}


					}


				}
				if (flag == true)
				{
					break;
				}
			}
			if (flag == true)
			{
				break;
			}
		}

	}

	return flag;
}

bool dia_forward_reverse(char** board, int length, char* word, int size)
{

	bool flag = false;
	for (int i = 0; i < size; i++)
	{
		for (int j = size - 1, l = 0, n = 0; j >= 0; j--, n++) {

			if (board[n][j] == word[l])
			{
				flag = false;
				for (int c = j - 1, k = n + 1; l < length; c--, k++)
				{
					l++;
					if (board[k][c] == word[l])
					{
						if (l == length - 1) {
							flag = true;
							break;
						}

					}
					else {
						break;
					}


				}


			}
			if (flag == true)
			{
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	if (flag != true) {
		bool flag = false;
		for (int i = 0; i < size; i++)
		{
			for (int j = size - 1, l = 0, n = 0 + i; j >= i; j--, n++) {

				if (board[n][j] == word[l])
				{
					flag = false;
					for (int c = j - 1, k = n + 1; l < length; c--, k++)
					{
						l++;
						if (board[k][c] == word[l])
						{
							if (l == length - 1) {
								flag = true;
								break;
							}

						}
						else {
							break;
						}


					}


				}
				if (flag == true)
				{
					break;
				}
			}
			if (flag == true)
			{
				break;
			}
		}
	}
	return flag;
}

bool dia_backward_reverse(char** board, int length, char* word, int size)
{

	bool flag = false;
	for (int i = 0; i < size; i++)
	{
		for (int j = 0, n = (size - 1) - i, l = 0; j < size - i; j++, n--) {

			if (board[n][j] == word[l])
			{
				flag = false;
				for (int c = j + 1, k = n - 1; l < length; c++, n--)
				{
					l++;
					if (board[k][c] == word[l])
					{
						if (l == length - 1) {
							flag = true;
							break;
						}

					}
					else {
						break;
					}


				}


			}
			if (flag == true)
			{
				break;
			}
		}
		if (flag == true)
		{
			break;
		}
	}
	if (flag != true)
	{

		bool flag = false;
		for (int i = 0; i < size; i++)
		{
			for (int j = 0, n = (size - 1) - i, l = 0; j < size - i; j++, n--) {

				if (board[n][j] == word[l])
				{
					flag = false;
					for (int c = j + 1, k = n - 1; l < length; c++, n--)
					{
						l++;
						if (board[k][c] == word[l])
						{
							if (l == length - 1) {
								flag = true;
								break;
							}

						}
						else {
							break;
						}


					}


				}
				if (flag == true)
				{
					break;
				}
			}
			if (flag == true)
			{
				break;
			}
		}
	}

	return flag;
}

void Game_pause(char* name, int score, int lifes)
{
	ofstream file("Pausegame.txt");
	file << name << " " << score << " " << lifes << endl;
	file.close();
}

bool game_resume(char* name, int& score, int& lifes)
{
	bool flag = false;
	ifstream file("Pausegame.txt");
	int i = 0;
	while (!file.eof()) {
		file >> name >> score >> lifes;
	}

	if (score != 0) {
		flag = true;
	}
	file.close();
	return flag;
}

void solves_word(char* word)
{
	fstream file("solves.txt", ios::app | ios::out);
	file << word << endl;
	file.close();
}

void game_play(char** board, int size, char* word, char* name, int score, int lifes, int lvl)
{

	read_board(board, size);
	display_board(board, size);
	if (lvl == 1)
	{
		bool flag = true;
		int length;
		bool mark = true;
		do{

			do{
				flag = true;
				length = word_input(word);
				if (word_checker(word, length) == false) {
					flag = false;
					lifes--;
					if (lifes == 0)
					{
						cout << "You lost the game" << endl;
						mark = false;
						break;
					}
					else
					{
						cout << "Life = " << lifes << endl;
					}
					cout << "Try Again:" << endl;
				}
				else {
					break;
				}
			} while (flag == false);
			if (mark == false)
			{
				break;
			}
			if (easy(board, length, word, size) == true)
			{
				score += 10;
				cout << "Score:" << score << endl;
				solves_word(word);
				flag = false;

			}
			else {
				lifes--;
				cout << "LIFE:" << lifes << endl;

			}
			if (lifes == 0) {
				cout << "YOU LOSE THIS GAME!" << endl;
				highrecode(score);
				ofstream file("Pausegame.txt");
				file.close();
				break;
			}
			if (pause_checker() == true) {
				Game_pause(name, score, lifes);
				cout << "GAME PAUSED!" << endl;
				break;
			}
		} while (flag == false);


	}
	else if (lvl == 2) {
		bool flag = true;
		int length;
		bool mark = true;
		do {

			do{
				flag = true;
				length = word_input(word);
				if (word_checker(word, length) == false) {
					flag = false;
					lifes--;
					if (lifes == 0)
					{
						cout << "You lost this game" << endl;
						mark = false;
						break;
					}
					else
					{
						cout << "Lifes = " << lifes << endl;
					}
					cout << "Try Again:" << endl;
				}
				else {
					break;
				}
			} while (flag == false);
			if (mark == false)
			{
				break;
			}
			if (intermediate(board, length, word, size) == true)
			{
				score += 10;
				cout << "Score:" << score << endl;
				solves_word(word);
				flag = false;
			}
			else {
				lifes--;
				cout << "LIFE:" << lifes << endl;
			}
			if (lifes == 2) {
				cout << "YOU LOSE THIS GAME!" << endl;
				highrecode(score);
				ofstream file("Pausegame.txt");
				file.close();
				break;
			}
			if (pause_checker() == true) {
				Game_pause(name, score, lifes);
				cout << "GAME PAUSED!" << endl;
				break;
			}
		} while (flag == false);
	}
	else if (lvl == 3) {
		int length;
		bool flag = true;
		bool mark = true;
		do{
			do {
				flag = true;
				length = word_input(word);
				if (word_checker(word, length) == false) {
					flag = false;
					lifes--;
					if (lifes == 0)
					{
						cout << "You lost this game" << endl;
						mark = false;
						break;
					}
					else
					{
						cout << "Lifes = " << lifes << endl;
					}
					cout << "Try Again:" << endl;
				}
				else {
					break;
				}
			} while (flag == false);
			if (mark == false)
			{
				break;
			}
			if (hard(board, length, word, size) == true)
			{
				score += 10;
				cout << "Score:" << score << endl;
				solves_word(word);
				flag = false;
			}
			else {
				lifes--;
				cout << "LIFE:" << lifes << endl;
			}
			if (lifes == 2) {
				cout << "YOU LOSE THIS GAME!" << endl;
				highrecode(score);
				ofstream file("Pausegame.txt");
				file.close();
				break;
			}
			if (pause_checker() == true) {
				Game_pause(name, score, lifes);
				cout << "GAME PAUSED!" << endl;
				break;
			}
		} while (flag == false);
	}
}

bool intermediate(char** board, int length, char* word, int size)
{

	bool flag = false;

	if (forward_row(board, length, word, size) == true || backward_row(board, length, word, size) == true)
	{
		flag = true;
	}
	else {
		if (forward_col(board, length, word, size) == true || backward_col(board, length, word, size) == true)
		{
			flag = true;
		}
		else {
			flag = false;
		}
	}
	return flag;
}

void highrecode(int score)
{
	int i = 0;
	const int index = 5;
	int clip[index] = {};
	ifstream file("highrecode.txt");
	while (!file.eof()) {
		file >> clip[i];
		i++;
	}
	file.close();
	int t = i + 1;
	int* temp = new int[t];
	for (int k = 0, g = 0; k < t; k++)
	{
		if (clip[g] > score) {
			temp[k] = clip[g];
			g++;
		}
		else {
			temp[k] = score;
			score = 0;
		}

	}
	ofstream ff("highrecode.txt");
	if (t > 4)
	{
		t = 5;
	}
	for (int z = 0; z < t; z++)
	{
		ff << temp[z] << endl;
	}
	ff.close();
	delete[]temp;
}

void high_read()
{
	const int s = 5;
	int clip[s] = {};
	int i = 0;
	cout << "HIGH SCORES:" << endl;
	ifstream file("highrecode.txt");
	while (!file.eof()) {
		file >> clip[i];
		i++;
	}
	file.close();
	for (int f = 0; f < s; f++)
	{
		if (clip[f] != 0) {
			cout << clip[f] << endl;
		}

	}
}

int max_finder(int* arr, int size)
{
	int max = arr[0];
	for (int k = 1; k < size; k++)
	{
		if (max < arr[k]) {
			max = arr[k];
		}

	}
	return max;
}

bool hard(char** board, int length, char* word, int size)
{

	bool flag = false;

	if (forward_row(board, length, word, size) == true || backward_row(board, length, word, size) == true || dia_forward(board, length, word, size) == true || dia_backward(board, length, word, size) == true)
	{
		flag = true;
	}
	else {
		if (forward_col(board, length, word, size) == true || backward_col(board, length, word, size) == true || dia_forward_reverse(board, length, word, size) == true || dia_backward_reverse(board, length, word, size) == true)
		{
			flag = true;
		}
		else {
			flag = false;
		}
	}
	return flag;
}


