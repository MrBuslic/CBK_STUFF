#ifndef _CLASS_MKS_
#define _CLASS_MKS_
///////////////
struct Mks_Ch
{
	USHORT Reg_12;
	USHORT Reg_3;
};
////////////////
class CMks
{
	Mks_Ch Ch[3];
	USHORT ADDR;
	//////////
	CMks(USHORT Adr_Mks);
	void Reset();
	void Connect(UINT n_Lin);
	void DisConnect(UINT n_Lin);
};
///////////////
#endif