#include "StdAfx.h"
#include "TW68XX.h"
#include "Fk68.h"

CVideoOut* CFk68::m_vOut=NULL;

CFk68::CFk68() :
m_buf(NULL)
{
	m_buf = new BYTE[768*576*2];
}

CFk68::~CFk68(void)
{
	delete[] m_buf;
}

UINT CFk68::Run()
{
	if(m_vOut != NULL)
	{
#if(1)
		while(!m_bExit);
#elif(1)
		for(int i=0; i<23; i++)
		{
			m_vOut->FuckSB(m_buf, NULL);
		}
#else
		for(int i=0; i<1000; i++)
		{
			m_vOut->ReverseBGR888(m_buf, m_buf, 704, 288);
		}
#endif
	}

	return 0;
}