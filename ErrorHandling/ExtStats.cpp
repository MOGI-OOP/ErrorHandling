#include "ExtStats.h"
#include <conio.h>
#include <stdio.h>




CExtStats::CExtStats()
{
	m_pDataArray = nullptr;
	m_nData = 0;
	Init();
}

void CExtStats::Init()
{
	m_median = 0.0;
}


int CExtStats::GetStats()
{
	double diff;
	int	nMedian = 0;

	m_average = 0.0;
	m_stdDev = 0.0;

	if (m_nData < 3)
	{
		//		throw invalid_argument("Nincs adat!.");
		throw CBasicStatException(m_nData);
	}

	// átlag
	for (int i = 0; i < m_nData; i++) m_average += m_pDataArray[i].data;
	m_average /= m_nData;
	// szórás, minimum, maximum
	for (int i = 0; i < m_nData; i++) {
		diff = m_pDataArray[i].data - m_average;
		m_stdDev += diff * diff;
	}
	m_stdDev = sqrt(m_stdDev) / (m_nData - 1);
	// median
	if (m_nData > 1) {
		Rendez();
		nMedian = m_nData / 2;
		m_median = m_pDataArray[nMedian].data;
	}
	

	printf("Extended statistics \n\n");

	printf("Adatok száma: %d\n", m_nData);
	printf("Átlag: %.3f\n", m_average);
	printf("Szórás: %.3f\n", m_stdDev);
	printf("Medián: %.3f\n", m_median);


	int ch = _getch();
	return 0;
}


