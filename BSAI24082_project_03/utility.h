#pragma once

#include<windows.h>

void getRowColbyLeftClick(int& rpos, int& cpos);

void gotoRowCol(int rpos, int cpos);

void color(int k);


enum Color {
	WHITE , BLACK
};
