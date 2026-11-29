#include "Elektronicky_index.h"
#include "CsvReader.h"
#include <stdio.h>
#include <sstream> 
#include <string>

using namespace std;
FILE* VyberKurzu(int kurz);

int PridejStudenta(int kurz);

void SmazatStudenta(int kurz);

void PridaniBodu(int kurz);

bool Prihlaseni(const char* jmeno, const char* heslo);


using namespace std;
int main()
{
	char jmeno[50];
	char heslo[50];
	while (true)
	{
		printf("\n+------------------------------------+\n");
		printf("|             PRIHLASENI             |\n");
		printf("+------------------------------------+\n");
		int c;
		while (true) {
			printf("| Zadejte uzivatelske jmeno (max. 49 zn.): ");

			if (scanf("%49s", &jmeno) != 1) {
				printf("Uzivatelske jmeno neni platne. Zadejte znovu.\n");
				while ((c = getchar()) != '\n' && c != EOF) {}	// Vyprazdni vstup az po konec radku nebo EOF
				continue;
			}
			// kontrola moc dlouheho vstupu
			c = getchar(); // Podiva se na dalsi znak hned za nactenym jmenem
			if (c != '\n' && c != EOF) {  // end of file
				printf("Uzivatelske jmeno je prilis dlouhe (max. 49 zn.). Zadejte znovu.\n");
				while ((c = getchar()) != '\n' && c != EOF) {}
				continue;
			}

			break;
		}

		printf("+------------------------------------+\n");

		while (true) {
			printf("| Zadejte heslo: ");
			if (scanf("%49s", &heslo) != 1) {
				printf("Heslo neni platne. Zadejte znovu.\n");
				while ((c = getchar()) != '\n' && c != EOF) {}	// Vyprazdni vstup az po konec radku nebo EOF
				continue;
			}
			// kontrola moc dlouheho vstupu
			c = getchar(); // Podiva se na dalsi znak hned za nactenym jmenem
			if (c != '\n' && c != EOF) {  // end of file
				printf("Heslo je prilis dlouhe (max. 49 zn.). Zadejte znovu.\n");
				while ((c = getchar()) != '\n' && c != EOF) {}
				continue;
			}

			break;
		}
		printf("+------------------------------------+\n");

		if (Prihlaseni(jmeno, heslo)) {
			printf("| Prihlaseni uspesne!                 |\n");
			printf("+------------------------------------+\n");
			break;
		}
		else {
			printf("| Chybne jmeno nebo heslo.           |\n");
			printf("+------------------------------------+\n");
			continue;
		}
	}

	// KOD PRO HOLUB

	if (strcmp(jmeno, "holub") == 0) 
	{
		int kurz;
		do
		{
			printf("\n+------------------------------------+\n");
			printf("|           VYBER KURZU              |\n");
			printf("+------------------------------------+\n");
			printf("| [1] kom                            |\n");
			printf("| [2] zkr                            |\n");
			printf("+------------------------------------+\n");
			printf("Zadejte cislo kurzu [1-2]: ");
			scanf("%d", &kurz);
			if (kurz != 1 && kurz != 2) {
				printf("Neplatny vyber kurzu. Zadejte 1 nebo 2.\n");
			}
		} while (kurz != 1 && kurz != 2); // ochrana proti neplatnemu vstupu

		FILE* f = VyberKurzu(kurz);
		if (f == NULL) {		// kontrola, zda se soubor podarilo otevrit
			return 1;		// pokud se soubor nepodarilo otevrit, program se ukonci s chybou
		}

		// TABULKA STUDENTU

		printf("\n%-4s | %-20s | %8s | %6s | %8s | %6s\n",									// - = zarovnani doleva, cisla = sirka sloupce
			"ID", "JMENO", "CVICENI", "TESTY", "ZKOUSKA", "ZNAMKA");
		printf("-----+----------------------+----------+--------+----------+-------\n");

		char radek[256];
		while (fgets(radek, sizeof(radek), f) != NULL) {		// cte radek po radku, dokud nenarazi na konec souboru
			radek[strcspn(radek, "\r\n")] = '\0';  // Odstrani koncove znaky radku (\r a \n) z nacteneho radku

			if (radek[0] == '\0') {		// kontrola proti prazdnemu radku, pokud je prazdny, preskoci se
				continue;
			}

			stringstream ss(radek);		// z retezce stream, ktery umoznuje cist radek po casti, oddelene znaky '|'
			string id, jmeno, cviceni, testy, zkouska, znamka;

			if (getline(ss, id, '|') &&
				getline(ss, jmeno, '|') &&
				getline(ss, cviceni, '|') &&
				getline(ss, testy, '|') &&
				getline(ss, zkouska, '|') &&
				getline(ss, znamka, '|')) {
				printf("%-4s | %-20s | %8s | %6s | %8s | %6s\n",
					id.c_str(), jmeno.c_str(), cviceni.c_str(),				// printf nezna string, a %s je typu const char* a funkce c_str() ho vraci
					testy.c_str(), zkouska.c_str(), znamka.c_str());
			}
		}


		int akce;

		do {
			printf("\n+------------------------------------+\n");
			printf("|             MENU AKCI              |\n");
			printf("+------------------------------------+\n");
			printf("| [1] Pridat studenta                |\n");
			printf("| [2] Smazat studenta                |\n");
			printf("| [3] Upravit body studenta          |\n");
			printf("| [4] Odhlasit se                    |\n");
			printf("+------------------------------------+\n");
			printf("Vase volba [1-4]: ");
			if (scanf("%d", &akce) != 1) {			// scanf vraci pocet uspesne nactenych hodnot, pokud nacte 0, znamena to, ze uzivatel zadal neplatny vstup
				printf("Neplatna volba.\n");
				fclose(f);
				return 1;
			}

			switch (akce) {
			case 1: {
				PridejStudenta(kurz);
			}break;

			case 2: {
				SmazatStudenta(kurz);
			}break;

			case 3: {
				PridaniBodu(kurz);
			}
			}
		} while (akce != 4);
		return 0;
	}
	else if (strcmp(jmeno, "havelkova") == 0) 
	{
		int kurz;
		do
		{
			printf("\n+------------------------------------+\n");
			printf("|           VYBER KURZU              |\n");
			printf("+------------------------------------+\n");
			printf("| [3] ma1                            |\n");
			printf("| [4] pc1t                           |\n");
			printf("+------------------------------------+\n");
			printf("Zadejte cislo kurzu [3-4]: ");
			scanf("%d", &kurz);
			if (kurz != 3 && kurz != 4) {
				printf("Neplatny vyber kurzu. Zadejte 3 nebo 4.\n");
			}
		} while (kurz != 3 && kurz != 4); // ochrana proti neplatnemu vstupu

		FILE* f = VyberKurzu(kurz);
		if (f == NULL) {		// kontrola, zda se soubor podarilo otevrit
			return 1;		// pokud se soubor nepodarilo otevrit, program se ukonci s chybou
		}

		// TABULKA STUDENTU

		printf("\n%-4s | %-20s | %8s | %6s | %8s | %6s\n",									// - = zarovnani doleva, cisla = sirka sloupce
			"ID", "JMENO", "CVICENI", "TESTY", "ZKOUSKA", "ZNAMKA");
		printf("-----+----------------------+----------+--------+----------+-------\n");

		char radek[256];
		while (fgets(radek, sizeof(radek), f) != NULL) {		// cte radek po radku, dokud nenarazi na konec souboru
			radek[strcspn(radek, "\r\n")] = '\0';  // Odstrani koncove znaky radku (\r a \n) z nacteneho radku

			if (radek[0] == '\0') {		// kontrola proti prazdnemu radku, pokud je prazdny, preskoci se
				continue;
			}

			stringstream ss(radek);		// z retezce stream, ktery umoznuje cist radek po casti, oddelene znaky '|'
			string id, jmeno, cviceni, testy, zkouska, znamka;

			if (getline(ss, id, '|') &&
				getline(ss, jmeno, '|') &&
				getline(ss, cviceni, '|') &&
				getline(ss, testy, '|') &&
				getline(ss, zkouska, '|') &&
				getline(ss, znamka, '|')) {
				printf("%-4s | %-20s | %8s | %6s | %8s | %6s\n",
					id.c_str(), jmeno.c_str(), cviceni.c_str(),				// printf nezna string, a %s je typu const char* a funkce c_str() ho vraci
					testy.c_str(), zkouska.c_str(), znamka.c_str());
			}
		}


		int akce;

		do {
			printf("\n+------------------------------------+\n");
			printf("|             MENU AKCI              |\n");
			printf("+------------------------------------+\n");
			printf("| [1] Pridat studenta                |\n");
			printf("| [2] Smazat studenta                |\n");
			printf("| [3] Upravit body studenta          |\n");
			printf("| [4] Konec programu                 |\n");
			printf("+------------------------------------+\n");
			printf("Vase volba [1-4]: ");
			if (scanf("%d", &akce) != 1) {			// scanf vraci pocet uspesne nactenych hodnot, pokud nacte 0, znamena to, ze uzivatel zadal neplatny vstup
				printf("Neplatna volba.\n");
				fclose(f);
				return 1;
			}

			switch (akce) {
			case 1: {
				PridejStudenta(kurz);
			}break;

			case 2: {
				SmazatStudenta(kurz);
			}break;

			case 3: {
				PridaniBodu(kurz);
			}
			}
		} while (akce != 4);
		return 0;
	}

	
}


// PRIHLASENI

bool Prihlaseni(const char* jmeno, const char* heslo)
{
	FILE* f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\prihlaseni.txt", "r");
	if (f == NULL) {
		perror("Chyba pri otevirani souboru prihlaseni");
		return false;
	}
	char radek[100];

	while (fgets(radek, sizeof(radek), f) != NULL) {		// cte radek po radku, dokud nenarazi na konec souboru, sizeof(radek) = velikost bufferu/pocet znaku, ktere se maji nacist
		radek[strcspn(radek, "\r\n")] = '\0'; // Odstrani znaky noveho radku na konci radku
		if (radek[0] == '\0') {
			continue; // Preskoci pripadny prazdny radek
		}

		stringstream ss(radek);
		string ulozeneJmeno;
		string ulozeneHeslo;
		if (getline(ss, ulozeneJmeno, '|') && getline(ss, ulozeneHeslo, '|')) {
			if (ulozeneJmeno == jmeno && ulozeneHeslo == heslo) {
				fclose(f);
				return true;
			}
		}
	}
	return false;
}


// VYBER KURZU

FILE* VyberKurzu(int kurz)
{
	const char* cesta = NULL;

	switch (kurz) {

	case 1:
		cesta = "D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\kom.txt";
		break;

	case 2:
		cesta = "D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\zkr.txt";
		break;

	case 3:
		cesta = "D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\ma1.txt";
		break;

	case 4:
		cesta = "D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\pc1t.txt";
		break;

	default:
		printf("Neplatny vyber kurzu.\n");
		return NULL;
	}

	FILE* f = fopen(cesta, "r");		// r - read, otevreni souboru pro cteni

	if (f == NULL) {
		perror("Chyba pri otevirani souboru pro cteni"); // Overini, zda se soubor podarilo otevrit
		return NULL;
	}

	return f;
}


// PRIDANI STUDENTA

int PridejStudenta(int kurz)
{
	bool chybiNovyRadek = false;
	FILE* f = VyberKurzu(kurz);
	char radek[100];
	int nejvyssiID = -1;

	while (fgets(radek, sizeof(radek), f) != NULL) {		// cte radek po radku, dokud nenarazi na konec souboru, sizeof(radek) = velikost bufferu/pocet znaku, ktere se maji nacist
		
		chybiNovyRadek = (strchr(radek, '\n') == NULL);	// poslední načtený řádek bez \n?
		stringstream ss(radek);
		string id;
		getline(ss, id, '|');
		int aktualniID = stoi(id);		// prevedeni stringu na int
		if (aktualniID > nejvyssiID) {
			nejvyssiID = aktualniID;
		}
	}

	if (ferror(f)) {
		perror("Chyba pri cteni souboru");
		fclose(f);
		return 1;
	}

	fclose(f);

	char jmeno[30];
	printf("Zadejte jmeno studenta: ");
	if (scanf(" %29[^|\n]", jmeno) != 1) {		// mezera preskoci bile znaky, ^| = vsechny znaky az do |, 29 = maximalni pocet znaku
		printf("Neplatne jmeno studenta.\n");
		return 1;
	}

	FILE* zapis;
	switch (kurz) {
	case 1:
		zapis = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\kom.txt", "a"); // a = append, otevreni souboru pro zapis na konec souboru
		break;
	case 2:
		zapis = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\zkr.txt", "a");
		break;
	case 3:
		zapis = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\ma1.txt", "a");
		break;

	case 4:
		zapis = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\pc1t.txt", "a");
		break;
	default:
		printf("Neplatny vyber kurzu.\n");
		return 1;
	}
	if (zapis == NULL) {
		perror("Chyba pri otevirani souboru pro zapis");
		return 1;
	}

	if (chybiNovyRadek) {
		fputc('\n', zapis);   // dokončí starý poslední řádek
	}

	if (fprintf(zapis, "%d|%s|0|0|0|F\n", nejvyssiID + 1, jmeno) < 0) {
		perror("Chyba pri zapisu studenta");
		fclose(zapis);
		return 1;
	}
	if (fclose(zapis) != 0) {
		perror("Chyba pri ukladani souboru");
		return 1;
	}

	printf("Student byl uspesne pridan s ID %d.\n", nejvyssiID + 1);
	return 0;
}

// SMAZANI STUDENTA

void SmazatStudenta(int kurz)
{
	FILE* f = VyberKurzu(kurz);
	char radek[100];
	string pole[10];
	int i = 0;
	int nejvyssiID = -1;
	printf("\n%-4s | %-20s | %8s | %6s | %8s | %6s\n",									// - = zarovnani doleva, cisla = sirka sloupce
		"ID", "JMENO", "CVICENI", "TESTY", "ZKOUSKA", "ZNAMKA");
	printf("-----+----------------------+----------+--------+----------+-------\n");
	while (fgets(radek, sizeof(radek), f) != NULL) {
		if (i >= 10) {
			printf("Chyba: Soubor obsahuje vice nez 10 studentu.\n");
			fclose(f);
			return;
		}
		pole[i] = radek;
		stringstream ss(radek);		// z retezce stream, ktery umoznuje cist radek po casti, oddelene znaky '|'
		string id, jmeno, cviceni, testy, zkouska, znamka;

		if (getline(ss, id, '|') &&
			getline(ss, jmeno, '|') &&
			getline(ss, cviceni, '|') &&
			getline(ss, testy, '|') &&
			getline(ss, zkouska, '|') &&
			getline(ss, znamka, '|')) {
			printf("%-4s | %-20s | %8s | %6s | %8s | %6s\n",
				id.c_str(), jmeno.c_str(), cviceni.c_str(),
				testy.c_str(), zkouska.c_str(), znamka.c_str());
		}

		getline(ss, id, '|');
		int aktualniID = stoi(id);		// prevedeni stringu na int
		if (aktualniID > nejvyssiID) {
			nejvyssiID = aktualniID;
		}
		i++;
	}
	fclose(f);

	int studentID;
	while (true) {
		printf("Zadejte ID studenta ke smazani: ");
		if (scanf("%d", &studentID) != 1) {
			printf("Neplatne ID. Zadejte cele cislo: ");
			while (getchar() != '\n'); // Vyprázdní vstu	
			continue;
		}
		if (studentID < 0 || studentID > nejvyssiID) {
			printf("Neplatne ID studenta. Zadejte hodnotu od 0 do %d.\n", nejvyssiID);
			continue;
		}
		break;
	}


	int pozice = -1;
	for (int j = 0; j < i; j++) {
		stringstream ss(pole[j]);
		string id;
		getline(ss, id, '|');

		if (id == to_string(studentID)) {
			pozice = j;
			break;
		}
	}

	switch (kurz) {
	case 1:
		f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\kom.txt", "w");		// w = write, zapis do souboru
		break;
	case 2:
		f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\zkr.txt", "w");
		break;

	case 3:
		f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\ma1.txt", "w");
		break;

	case 4:
		f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\pc1t.txt", "w");
		break;
	}

	if (f == NULL) {
		perror("Chyba pri otevirani souboru pro zapis");
		return;
	}

	for (int j = 0; j < i; j++) {
		if (j != pozice) {
			fprintf(f, "%s", pole[j].c_str());		// zapise se vsechny radky, krome toho, ktery ma byt smazan
		}
	}

	fclose(f);
	printf("Student byl smazan.\n");
}

// PRIDANI BODU

void PridaniBodu(int kurz)
{
	FILE* f = VyberKurzu(kurz);
	char radek[100];
	string pole[10];
	int i = 0;
	int nejvyssiID = -1;
	printf("\n%-4s | %-20s | %8s | %6s | %8s | %6s\n",									// - = zarovnani doleva, cisla = sirka sloupce
		"ID", "JMENO", "CVICENI", "TESTY", "ZKOUSKA", "ZNAMKA");
	printf("-----+----------------------+----------+--------+----------+-------\n");
	while (fgets(radek, sizeof(radek), f) != NULL)	//fgets cte dokud nenarazi na konec radku \n
	{
		if (i >= 10) {
			printf("Chyba: Soubor obsahuje vice nez 10 studentu.\n");
			fclose(f);
			return;
		}
		stringstream ss(radek);		// z retezce stream, ktery umoznuje cist radek po casti, oddelene znaky '|'
		string id, jmeno, cviceni, testy, zkouska, znamka;

		if (getline(ss, id, '|') &&
			getline(ss, jmeno, '|') &&
			getline(ss, cviceni, '|') &&
			getline(ss, testy, '|') &&
			getline(ss, zkouska, '|') &&
			getline(ss, znamka, '|')) {
			printf("%-4s | %-20s | %8s | %6s | %8s | %6s\n",
				id.c_str(), jmeno.c_str(), cviceni.c_str(),
				testy.c_str(), zkouska.c_str(), znamka.c_str());
		}

		getline(ss, id, '|');
		int aktualniID = stoi(id);		// prevedeni stringu na int
		if (aktualniID > nejvyssiID) {
			nejvyssiID = aktualniID;
		}

		pole[i] = radek;
		i++;
	}

	fclose(f);

	int studentID = 0, vyber = 0, body = 0;

	while (true) {

		printf("Zadejte ID studenta, kteremu chcete pridat body: ");
		if (scanf("%d", &studentID) != 1) {
			printf("Neplatne ID.\n");
			continue;
		}
		if (studentID < 0 || studentID > nejvyssiID) {
			printf("Neplatne ID studenta. Zadejte hodnotu od 0 do %d.\n", nejvyssiID);
			continue;
		}
		break;
	}

	printf("\n+------------------------------------+\n");
	printf("|           PRIDANI BODU             |\n");
	printf("+------------------------------------+\n");
	printf("| [1] Cviceni                        |\n");
	printf("| [2] Test                           |\n");
	printf("| [3] Zkouska                        |\n");
	printf("+------------------------------------+\n");
	while (true) {
		printf("Zadejte, do ktere casti chcete pridat body [1-3]: ");
		if (scanf("%d", &vyber) != 1) {
			printf("Neplatny vyber.\n");
			while (getchar() != '\n'); // Vyprázdní vstupní buffer
			continue;
		}
		if (vyber < 1 || vyber > 3) {
			printf("Neplatny vyber. Zadejte hodnotu od 1 do 3.\n");
			continue;
		}
		break;
	}

	printf("A nyni zadejte pocet bodu, kolik chcete pridat: ");
	if (scanf("%d", &body) != 1) {
		printf("Neplatne cislo.\n");
		return;
	}

	int pozice = -1;
	for (int j = 0; j < i; j++) {
		stringstream hledani(pole[j]);
		string idRadku;
		getline(hledani, idRadku, '|');

		if (idRadku == to_string(studentID)) {
			pozice = j;
			break;
		}
	}

	stringstream ss(pole[pozice]);

	string id, jmeno, cviceniStr, testStr, zkouskaStr, znamkaStr;

	getline(ss, id, '|');
	getline(ss, jmeno, '|');
	getline(ss, cviceniStr, '|');
	getline(ss, testStr, '|');
	getline(ss, zkouskaStr, '|');
	getline(ss, znamkaStr, '|');

	int cviceni = stoi(cviceniStr);
	int test = stoi(testStr);
	int zkouska = stoi(zkouskaStr);

	switch (vyber) {
	case 1:
		cviceni += body;
		break;

	case 2:
		test += body;
		break;

	case 3:
		zkouska += body;
		break;

	default:
		printf("Neplatny vyber.\n");
		return;
	}

	int celkemBodu = cviceni + test + zkouska;
	string znamka;
	if (celkemBodu >= 90) {
		znamka = "A";
	}
	else if (celkemBodu >= 80) {
		znamka = "B";
	}
	else if (celkemBodu >= 70) {
		znamka = "C";
	}
	else if (celkemBodu >= 60) {
		znamka = "D";
	}
	else if (celkemBodu >= 50) {
		znamka = "E";
	}
	else {
		znamka = "F";
	}

	pole[pozice] = id + "|" + jmeno + "|" + to_string(cviceni) + "|" + to_string(test) + "|" + to_string(zkouska) + "|" + znamka + "\n";


	switch (kurz) {

	case 1:
		f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\kom.txt", "w");
		if (f == NULL) {
			perror("Chyba pri otevirani souboru pro zapis");
			return;
		}
		break;

	case 2:
		f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\zkr.txt", "w");
		if (f == NULL) {
			perror("Chyba pri otevirani souboru pro zapis");
			return;
		}
		break;

	case 3:
		f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\ma1.txt", "w");
		if (f == NULL) {
			perror("Chyba pri otevirani souboru pro zapis");
			return;
		}
		break;

	case 4:
		f = fopen("D:\\Skola\\PC1T\\final\\Elektronicky_index\\data\\pc1t.txt", "w");
		if (f == NULL) {
			perror("Chyba pri otevirani souboru pro zapis");
			return;
		}
		break;
	}

	for (int j = 0; j < i; j++) {
		fprintf(f, "%s", pole[j].c_str());
	}

	fclose(f); // uvolni systemove prostredky a zajisti, ze se data v poradku uvolni z pameti
	printf("Soubor byl uspesne aktualizovan!\n");
}