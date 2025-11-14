#pragma once
#include "CBasicStats.h"




class CExtStats :  public CBasicStats
{

public: 
	CExtStats();


	double m_median;


	void Init();
	int GetStats();

};

