#include "StdAfx.h"
#include "Mks_Class.h" 
#include "Dima_Files/Func_MKS.h"
///////////////////
/*
Mks Mass_Mks[8];
void Connect_Mks(UINT num_th_Lin)
{
	if(num_th_Lin == 0xFFFFFFFF) return;
	/////////////////
	UINT n_MKS = div(num_th_Lin, 48).quot;
	UINT n_Ch =  div(div(num_th_Lin, 48).rem, 16).quot;
	UINT n_Lin = div(div(num_th_Lin, 48).rem, 16).rem;
	/////////////////
	Mass_Mks[n_MKS].Ch[n_Ch].Reg_12 |= (1<<n_Lin);

}
*/
CMks::CMks(USHORT Adr_Mks)
{
	ADDR = Adr_Mks;

}
////////////////
void CMks::Reset()
{
	
}
////////////////
void CMks::Connect(UINT n_Lin)
{

}
////////////////
void CMks::DisConnect(UINT n_Lin)
{

}
////////////////
