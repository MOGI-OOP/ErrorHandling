// ErrorHandling.cpp
//

#include "..\..\MenuTest\\MenuTest\_ProgramMenu.h"
#include "..\..\MenuTest\\MenuTest\_InputUtils.h"
#include "extStats.h"
#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include <stdexcept>

using namespace std;

CProgramMenu mainMenu;
CExtStats	stats;

int DataInput()
{
	double adat;
	int result;

	system("cls");
	SetColor(1, 14);
	printf("\n\nAdatbevitel\n\n");
	do {
		adat = 0.0;
		system("cls");
		printf("\n\nAdatbevitel\n\n");
		SetTerminalCursorPos(0, 10);
		printf("Írja be a %d. adatot (ENTER a kilépéshez): ", stats.m_nData);
		result = InputDouble(&adat, 1);
		if (result > 0) stats.AddData(adat);
	} while (result > 0);

	return 0;
}


int Listaz()
{
	double adat;
	int i, chw, vege = 0, rows=0;

	system("cls");
	SetColor(1, 14);
	for (i = 0; i < stats.m_nData; i++) {
		if (i % 12 == 0) {
			if (i>0) chw = _getch();
			system("cls");
			SetColor(1, 14);
			printf("\n\nAdat lista\n\n");
			printf_s("No:%d\t\tAdst:%.4lf\n", i, stats.m_pDataArray[i].data);
		}
		else printf_s("No:%d\t\tAdst:%.4lf\n", i, stats.m_pDataArray[i].data);
	}
	chw = _getch();

	return 0;
}


int DataRead()
{
	double adat;
	char pFN[256];
	int result, chw;

	system("cls");
	SetColor(11, 12);
	printf("\n\nAdat fájl megadása\n\n");



	system("cls");
	printf("Írja be a fájl nevét: ");
	result = InputStr(pFN, 256);								
	if (result == 0) strcpy_s(pFN, 256, "c:\\t\\meresek.txt");	
	stats.ReadDataFile(pFN);
	chw = _getch();												
	return result;
}


int Statistics()
{
	system("cls");
	printf("\n\nStatisztika\n\n");
	try {
		stats.GetStats();
	}
	//catch (invalid_argument e) {
	catch (CBasicStatException e) {
			printf("\n%s (%d) \n", e.what(), e.getValue());
	}

	_getch();
	return 0;
}

int main()
{
	char str[32], ch;
	double dbl;
	int result, menuSelected = -1;
	SetColor(14, 1);
	system("cls");
	char timestr[32];

	mainMenu.AddTitle("Program menü");

	mainMenu.AddMenuItem("Adat törlés");
	mainMenu.AddMenuItem("Adatbevitel");
	mainMenu.AddMenuItem("Olvasás fájlból");
	mainMenu.AddMenuItem("Lista");
	mainMenu.AddMenuItem("Rendez");
	mainMenu.AddMenuItem("Statisztika");
	mainMenu.AddMenuItem("Kilépés", 0);

	do {
		SetColor(14, 1);
		menuSelected = mainMenu.ShowMenu();
		switch (menuSelected) {
		case 1: stats.Init();
			break;
		case 2: DataInput();
			break;
		case 3: DataRead();
			break;
		case 4: Listaz();
			break;
		case 5: stats.Rendez();
			Listaz();
			break;
		case 6: Statistics();
			break;


		//case 5: system("cls");
		//	printf("\n\nString bevitel\n\n");
		//	printf("Írjon be egy stringet: ");
		//	result = InputStr(str, 32);
		//	if (result > 0) printf("\nA beírt string: %s\n", str);
		//	else printf("\nNem sikerült a beolvasás!\n");
		//	ch = _getch();
		//	break;
		}

	} while (menuSelected != 0);

	system("cls");

}

