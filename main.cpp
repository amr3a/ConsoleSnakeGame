#include<iostream>
#include<conio.h>
#include<cstdlib>
#include<ctime>
#include<Windows.h>
#include<vector>
using namespace std;
struct Point {
	int X;
	int Y;
};
Point Temp;
struct stSnake {
	Point Head;
	

	struct stTail {
		int TailX;
		int TailY;
	};
	
	vector<Point> Tails;
	
	stSnake() {
		Head.X = 7;
		Head.Y = 4;
		Point tail;
		tail.X = Head.X  - 1;
		tail.Y = Head.Y ;
		Tails.push_back(tail);
		tail.X = Head.X  - 2;
		tail.Y = Head.Y ;
		Tails.push_back(tail);
		tail.X = Head.X  - 3;
		tail.Y = Head.Y ;
		Tails.push_back(tail);
	}
	void SetSnakeTails() {
		Point temp;
		for (Point& tail : Tails) {
			temp = tail;
			tail = Temp;
			Temp = temp;
		}
	}
};
struct stFruit {
	int X = 13;
	int y = 20;
};
stSnake Snake;
stFruit Fruit;

void PrintSpaces(int NumberOfSpaces) {
	for (int i = 1; i <= NumberOfSpaces - 1; i++) {
		cout << " ";
	}
}
void Draw() {
	
	int Width = 50;
	int Height = 28;
	for (int i = 0; i <= Height;i++) {

		for (int j = 0; j <= Width; j++) {
		
			if (i == 0 || j == 0) {
				cout << "* ";
			}
			else if (i == Height ) {
				cout << "* ";
			}
			else if (j == Width) {
				PrintSpaces(Width);
				cout << "*";
			}
			/*else if (i == Snake.Head.Y  && j == Snake.Head.X ) {
				cout << "#";
			}*/
			else {
				cout << " ";
			}
		}
		cout << "\n";
	}
}
void Move() {
	char moveing;
	if (_kbhit()) {
		moveing = char(_getch());

		switch (moveing) {
		case 'A':
		case 'a':
			Snake.Head.X --;
			break;
		case 'W':
		case 'w':
			Snake.Head.Y --;
			break;
		case 'D':
		case 'd':
			Snake.Head.X ++;
			break;
		case 's':
		case 'S':
			Snake.Head.Y ++;
			break;

		}
	}
}
void SetCursor(int x = Snake.Head.X , int y = Snake.Head.Y ) {

	COORD pos;
	pos.X = x;
	pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

	

 }
void DrawFruit() {

	SetCursor(Fruit.X, Fruit.y);
	cout << "0";
}
void ClearFruit() {
	SetCursor(Fruit.X,Fruit.y);
	cout << " ";
}

void DrawSnake() {
	for (Point Tail : Snake.Tails) {
		SetCursor(Tail.X,Tail.Y);
		cout << "#";
	}
	SetCursor();
	cout << "@";
}
void ClearSnake() {
	for (Point Tail : Snake.Tails) {
		SetCursor(Tail.X, Tail.Y);
		cout << " ";
	}
	SetCursor();
	cout << " ";
}
void MoveSnake() {

	DrawSnake();
	Sleep(100);
	ClearSnake();
	Temp = Snake.Head;
	Move();


	Snake.SetSnakeTails();
}
void IfSnakeCrossBorders(bool& KeepPlaying ) {
	if (Snake.Head.X  == 0 || Snake.Head.X  == 100) {
		cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
		
		KeepPlaying = false;
	}
	else if (Snake.Head.Y  == 0) {
		cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";

		KeepPlaying = false;
	}
	else if (Snake.Head.Y  == 28) {
		cout << "\n\n";
	
		KeepPlaying = false;
	}
	DrawSnake();
}

int main() {
	srand(time(NULL));
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(hConsole,&cursorInfo);

	cursorInfo.bVisible = 0;

	SetConsoleCursorInfo(hConsole, &cursorInfo);

	 Draw();


	 bool KeepPlaying = true;
	while (KeepPlaying) {
		system("color 0F");
		DrawFruit();
		//DrawSnake();
		MoveSnake();
		
		if (Snake.Head.X  == Fruit.X && Snake.Head.Y  == Fruit.y) {
			ClearFruit();
			Fruit.X = rand() % (97 - 0 + 1) + 0;
			Fruit.y = rand() % (24 - 0 + 1) + 0;
			Snake.Tails.push_back({ Snake.Tails.back().X -1 , Snake.Tails.back().Y });
		}
		
		IfSnakeCrossBorders(KeepPlaying);
	}

	return 0;
}