#pragma once

#include <stdexcept>

using namespace std;

// Custom exception class
class CBasicStatException : public exception {
private:
    int value;
public:
    // Constructor
    CBasicStatException(int val) : value(val) {}

    // Override what() method
    const char* what() const noexcept override {
        return  "Túl kevés adatunk van! ";
    }

    // Optional: method to get the invalid value
    int getValue() const {
        return value;
    }
};


typedef struct statAdat
{
	double	data;
	long long timeMod;
} STATADAT_TYPE;


class CBasicStats
{
public:
	CBasicStats();
	~CBasicStats();

	STATADAT_TYPE *m_pDataArray;
	int		m_nData;
	double	m_average;
	double	m_stdDev;

	int m_statOk;

	void Init();
	void ResetStats();
	int AddData(double adat, long long time=0);
    int ReadDataFile(char *pFn);

	int GetStats();
	int Rendez();
};

