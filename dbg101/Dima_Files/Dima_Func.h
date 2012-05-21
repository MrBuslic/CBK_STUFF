

#ifndef _DIMA_FUNC_
#define _DIMA_FUNC_


/////////////////////
//extern void kaka(UINT a);
extern void Print_4_PKO(CString sss);
extern void Init_All();
extern void Exit_All();
extern void pwU(UINT U);
extern void pw27(UINT MapSby);
extern void pw27_Tech(UINT MapSby);
extern void scReset();
extern void pwCtr(UINT MapSby);
extern void pwCtr_Tech(UINT MapSby);
extern void ptPut_U(float U);
extern void ptPut_on(UINT MapSby, UINT Lin);
extern void ptPut_off(UINT MapSby, UINT Lin);
extern UINT ptGet_i0(UINT MapSby, UINT Lin);
extern UINT ptGet_u1(UINT MapSby, UINT Lin);
extern UINT ptGet_flg();
extern void imPut_on(UINT MapSby, UINT Lin, UINT L, UINT k, UINT U, UINT Cnt);
extern void imPut_off();
extern void imGet_on(UINT MapSby, UINT Lin);
extern UINT imGet_off();
extern void pko(UINT MapSby_tr, UINT MapSby_rs, BOOL Reset_Reg_PKO);
extern void pkoGet(int n_reg, UINT* data);
extern void pkoPut(int n_reg, UINT data);
extern double Get_Curr_Pit_start();
extern double Get_Curr_Pit();
extern double Get_Curr_I();
extern double Get_Curr_P();
extern void hold(UINT MapSby);
extern void Mjr_ON();
extern void Mjr_OFF();
extern void Catch_Set(BOOL p, BOOL t, BOOL w, BOOL r, UINT adr);
extern int Catch_Get();
extern void Catch_off();
extern void Set_Rn();
extern void tPrint(CString sss);
extern void myBeep(UINT Err);
extern int CSum_OPO(UINT adrs, UINT adre, UINT* sum, UINT start_sum, UINT crc32);
extern void mkslinInit(UINT n_sig, UINT tip_sig, UINT n_lin_A, UINT n_lin_B, UINT n_lin_C, UINT n_lin_D,
		               UINT n_lin_A1 = 0xFFFFFFFF , UINT n_lin_B1 = 0xFFFFFFFF, UINT n_lin_C1 = 0xFFFFFFFF, UINT n_lin_D1 = 0xFFFFFFFF);

extern void spko(UINT MapSby_rs);
extern int Put_spko(UINT MapSby, UINT kol, UCHAR* buf);
extern int Get_spko(UINT MapSby, UINT col, UCHAR* buf);

extern UINT GlobErr;
extern int Put_sken(UINT MapSby,UINT k01,UINT colbit,UCHAR* buf);
extern int Get_sken(UINT MapSby,UINT k01,UCHAR* buf);
extern int Clk_sken(UINT MapSby,UINT k01,UINT colbit);

extern UINT TM_Get();

extern int Test_sken(UINT MapSby,UINT k01,UINT colbit,UCHAR* bufo,UCHAR* bufi);//bufo данные на передачу, bufi данные на прием 
extern int Test_LA48(void);
extern int Tget_pko(UINT MapSby, UINT col, UCHAR* buf);
extern int Tput_pko(UINT MapSby, UINT col, UCHAR* buf);

extern void mcSwitch(UINT vectmc0, UINT vectmc1);
extern void mcbcMsg(UINT mc, UINT cw, UINT* data_in, UINT* data_out);
extern void mcrtMsg_Put(UINT mc, UINT sw, UINT* data_in);
extern void mcrtMsg_Get(UINT mc, UINT rt, UINT sa, UINT* data_out);
extern void t_pw27(UINT MapSby);
extern void pwCtr_rez_BVM(UINT MapSby);
extern void MV_Enable(int on_off);

extern int teleDump();
/////////////////////
#endif