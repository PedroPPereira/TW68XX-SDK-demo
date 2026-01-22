//////////////////////////////////////////////////////////////////////
// WavePacket.h: interface for the CWavePacket class.
//////////////////////////////////////////////////////////////////////

#if !defined(__WAVEPACKET_H_)
#define __WAVEPACKET_H_

class CWavePacket
{
public:
	CWavePacket();
	virtual ~CWavePacket();

	bool		Initialize(ULONG len);
	bool		Initialize(PBYTE pBuff, ULONG len);
	void		Invalidate();
	LPWAVEHDR	WaveHdr(){return &m_hdr;}
	void		SetBusy(bool isBusy){m_isBusy=isBusy;}
	bool		IsBusy(){return m_isBusy;}
	PBYTE		Buffer(){return m_pBuff;}

protected:
	WAVEHDR	m_hdr;
	PBYTE	m_pBuff;
	bool	m_isAlloc;
	ULONG	m_bufLen;
	bool	m_isBusy;
};

#endif // !defined(__SAMPLE_H_)
