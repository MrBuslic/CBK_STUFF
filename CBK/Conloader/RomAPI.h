////////////////////////////////////////////////////////////////////
// Rom.h

#ifndef _ROMAPI_H_
#define _ROMAPI_H_

#define CBKFLASH_API_I __declspec(dllimport)

typedef void (*LogProc)(LPCSTR log);

class CBKFLASH_API_I CRom
{
// Construction
public:
	CRom(LogProc pLogProc, BOOL* pStopPressed);
	~CRom();

// Functions
public:
	BOOL	Init(LPCTSTR comName);
	BOOL	ModelOpen(LPCTSTR mName);
	BOOL	ModelClose();
	BOOL	IsModelOpened();

	BOOL	ModelWrite();
	BOOL	ModelCompare();
	BOOL	ModelSectorsClean();

	BOOL	ChipClean();

	ULONG	GetModelSegmentCount();
	void	GetModelSectors(int *sectors);

	//BOOL	SectorClean(ULONG index);
	//ULONG	SectorRead(ULONG index, ULONG* &block);
	//BOOL	SectorWrite(ULONG index);

	//ULONG	SegmentRead(int index, ULONG* &block);
	//BOOL	SegmentWrite(int index);
	
	//ULONG	TopSegRead(ULONG* &block);
	//BOOL	TopSegWrite();
// Members
public:
	BOOL*		m_pStopPressed;
};

#endif

