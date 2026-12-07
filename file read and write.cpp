//#include<iostream>
//#include<fstream>
//#include<string>
//#include<windows.h>
//#include"myconsole.h"
//#include"mygraphics.h"
//using namespace std;
//int main()
//{
//	ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);
//	Sleep(500);
//	/*string st = "Muneeba Atif";
//	ofstream out("write.txt");
//	out << st;*/
//	string st2;
//	ifstream map("map-100.txt");
//	if (!map.is_open())
//	{
//		cout << "Could not open map1.txt\n";
//		return 1;
//	}
//	//getline(in, st2);
//	//cout << st2;
//
//
//	const int ROWS = 100, COLS = 150;
//	int grid[ROWS][COLS];
//
//	for (int i = 0; i < ROWS; i++)
//		for (int j = 0; j < COLS; j++)
//			map >> grid[i][j];   // >> skips spaces and newlines automatically
//	ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);
//	Sleep(500);
//	myRect(1, 1, 3000, 4000,RGB(100,89,120), RGB(100, 89, 120));
//	const int CELL = 11;                      // 150 cells x 11 = 1650 px wide, fits your screen
//	COLORREF green = RGB(0, 170, 0);
//	COLORREF blue = RGB(0, 0, 170);
//
//	for (int i = 0; i < ROWS; i++)
//	{
//		for (int j = 0; j < COLS; j++)
//		{
//			int x = j * CELL;
//			int y = i * CELL;
//
//			if (grid[i][j] == 2)
//				myRect(x, y, x + CELL, y + CELL, green, green);
//			else if (grid[i][j] == 3)
//				myRect(x, y, x + CELL, y + CELL, blue, blue);
//			//else if (grid[i][j] == 4)
//			//	myRect(x, y, x + CELL, y + CELL, green, green);
//
//		}
//	}
////	int count = 0;
////for (int i = 0; i < ROWS; i++)
////    for (int j = 0; j < COLS; j++)
////        if (grid[i][j] == 2) count++;
////cout << "Number of 2s: " << count << "\n";
////	
//		
//	//cout << "test value: "<<grid[50][100];         //Test values
//
//	int key;
//	do {
//		key = CheckKeyPressed1();
//		cout << "\n" << key;
//	} while (key != 27);
//	
//	return 0;
//}