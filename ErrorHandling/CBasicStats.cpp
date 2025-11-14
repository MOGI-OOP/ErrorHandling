#include "CBasicStats.h"
#include "..\..\MenuTest\MenuTest\_ProgramMenu.h"
#include "..\..\MenuTest\MenuTest\_InputUtils.h"
#include <conio.h>
#include <stdio.h>


int CompareData(const void* pRec1, const void* pRec2)
{
	
	STATADAT_TYPE* pTco1 = (STATADAT_TYPE*)pRec1, * pTco2 = (STATADAT_TYPE*)pRec2;
	
	if (pTco1->data < pTco2->data) return -1;
	if (pTco1->data > pTco2->data) return 1;
	return 0;
}


CBasicStats::CBasicStats()
{
	m_pDataArray = nullptr;
	m_nData = 0;
	Init();
}

CBasicStats::~CBasicStats()
{
	if (m_pDataArray != nullptr) {
		delete[] m_pDataArray;
		m_pDataArray = nullptr;
	}
}

void CBasicStats::Init()
{
	if (m_pDataArray != nullptr) {
		delete[] m_pDataArray;
		m_pDataArray = nullptr;
	}
	m_nData = 0;
	m_average = 0.0;
	m_stdDev = 0.0;

	ResetStats();
}

void CBasicStats::ResetStats()
{
	m_statOk = 0;

	m_average = 0.0;
	m_stdDev = 0.0;
}

int CBasicStats::AddData(double adat, long long time /*= 0*/)
{
	STATADAT_TYPE *pTempData, data2add;
	int i;

	data2add.data = adat;
	data2add.timeMod = time;
	if (m_nData < 1) {		// elsö adat
		m_pDataArray = new STATADAT_TYPE[1];
		if (m_pDataArray == nullptr) return -1;	// hiba
		m_pDataArray[0] = data2add;
		m_nData = 1;
		return 0;
	}
	// további adatok
	pTempData = new STATADAT_TYPE[m_nData];
	if (pTempData == nullptr) return -1;
	for (i = 0; i < m_nData; i++) pTempData[i] = m_pDataArray[i];
	delete[] m_pDataArray;
	m_pDataArray = new STATADAT_TYPE[m_nData + 1];
	if (m_pDataArray == nullptr) return -1;
	for (i = 0; i < m_nData; i++) m_pDataArray[i] = pTempData[i];
	m_pDataArray[m_nData] = data2add;
	m_nData++;
	delete[] pTempData;
	ResetStats();
}


int CBasicStats::ReadDataFile(char* pFn)
{
	FILE* fp;
	int  ch0 = 0, result, nOk=0;
	char* pChar, pLine[256];
	double adatD;

	if (FileExists(pFn, NULL, NULL) == 0) {
		printf("\nA megadott fájl nem létezik: %s\n", pFn);
		ch0 = _getch();
		return -1;
	}
	fopen_s(&fp, pFn, "r");
	if (fp == NULL) {
		printf("\nFájl megnyitási hiba!");
		ch0 = _getch();
		return -2;
	}
	do {
		pChar = fgets(pLine, 256, fp);
		if (pChar != NULL) {
			int result = sscanf_s(pLine, "%lf", &adatD);
			if (result > 0) {
				AddData(adatD);
				nOk++;
			}
		}
	} while (pChar != NULL);
	printf("\nBeolvasva %d adat.", nOk);
	return nOk;
}


int CBasicStats::GetStats()
{
	double diff;

	m_average = 0.0;
	m_stdDev = 0.0;

	if (m_nData<3 )
	{
//		throw invalid_argument("Nincs adat!.");
		throw CBasicStatException(m_nData);
	}

	// átlag
	for (int i = 0; i < m_nData; i++) m_average += m_pDataArray[i].data;
	m_average /= m_nData;
	// szórás, minimum, maximum
	for (int i = 0; i < m_nData; i++) {
		diff = m_pDataArray[i].data-m_average;
		m_stdDev += diff*diff;
	}
	m_stdDev = sqrt(m_stdDev)/ (m_nData-1);

	printf("Adatok száma: %d\n", m_nData);
	printf("Átlag: %.3f\n", m_average);
	printf("Szórás: %.3f\n", m_stdDev);
	int ch=_getch();
	return 0;
}


int CBasicStats::Rendez()
{

	// sort known packets
	if (m_nData < 2) return -1;
	qsort(m_pDataArray, m_nData, sizeof(STATADAT_TYPE), CompareData);
	return 0;
}


