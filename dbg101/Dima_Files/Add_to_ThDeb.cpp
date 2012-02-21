#ifndef _ADD_TO_THDEB_
#define _ADD_TO_THDEB_
////////////////////////////////////////////////////
////////////////////////////////////////////////////
//extern CString Path_4_TestPKO;
//extern CString Test_PKO_OSTPO_DIR;
//extern void Test_Pko(HANDLE hCom_port, void* Print_Fun, CString SysDir);
extern HANDLE hCom2;
extern int OnLoadRom(void);
extern int InitKernel();
extern int OnLoadRom1(CString fName);
extern UINT PtoF(UINT adr);
extern int Stend_Type;

CString out_str = "";
CString dim_str = direct;
dim_str.TrimLeft();
dim_str.Replace('(', ' ');
dim_str.Replace(')', ' ');
dim_str.Replace(',', ' ');
dim_str.Replace('/', ' ');
dim_str.Replace('<', ' ');
dim_str.Replace('>', ' ');
//////////////////////////////
			int aaa = 0;
			CString my_s[50];
			int ii;
			for(ii = 0; ii<48; ii++)
			{
				aaa = dim_str.FindOneOf(" \t");
				if(aaa == -1)
				{
					my_s[ii] = dim_str;
					break;
				}
				my_s[ii] = dim_str.Left(aaa);
				dim_str.Delete(0, aaa);
				dim_str.TrimLeft();
			}
			my_s[ii+1].Empty();


//////////////////////////////
	if(my_s[0].CompareNoCase("loadrom") == 0)
	{
		if(my_s[1].IsEmpty()){prmdier(Errs); continue;}
		prmdi(direct);
		//pwU(fpere(my_s[1]));
		int tty=OnLoadRom1(my_s[1]);
		//if(tty)	 tty=InitKernel();
			if(tty)
			{
				out_str.Format("# Ошибка при выполнении %s", direct);
				prmdier(out_str);
			}

		continue;
	}
	if(my_s[0].CompareNoCase("pwU") == 0)
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);
		pwU(fpere(my_s[1]));
		continue;
	}
	///////////// HEDGER: added by me
	if(my_s[0].CompareNoCase("setClean") == 0)
	{
		bCleanRun = true;
		continue;
	}
	if(my_s[0].CompareNoCase("tele") == 0)
	{
		if(!my_s[1].IsEmpty()) {prmdier(Errs); continue;}
		prmdi(direct);
		CString s;
		if (!VisaWrapper::Instance().IsValid())
		{
			prmdi("# Ошибка инициализации устройств VISA, выполнение невозможно");
			continue;
		}
		gruppa[0] = VisaWrapper::Instance().Teledata();
		s.Format("#  0x%8X", gruppa[0]);
		prmdi(s);

		continue;
	}
	if(my_s[0].CompareNoCase("kpaping") == 0)
	{
		CString log;
		if (mclient->IsValid())
		{
			//_stprintf(mclient->TxMsg()->data, "Hey there!");
			mclient->PostData();
			log.Format("#  KeepAlive sent");
		}
		else
			log.Format("#  KeepAlive FAILED!");
		prmdi(log);

		continue;
	}
	if(my_s[0].CompareNoCase("kpasend") == 0)
	{
		CString log;
		int argsPos = direct.Find(' ');
		CString allParms = direct.Right(direct.GetLength()-argsPos);
		if (mclient->IsValid())
		{
			//_stprintf(mclient->TxMsg()->data, "%s", allParms );
			// TODO: fixme
			mclient->PostData();
			log.Format("#  Message sent");
		}
		else
			log.Format("#  Message FAILED!");
		prmdi(log);

		continue;
	}
	//////////// HEDGER: end
	if((my_s[0].CompareNoCase("pwPut_27") == 0)||(my_s[0].CompareNoCase("pwPut_27_0") == 0)||(my_s[0].CompareNoCase("pwPut_27_1") == 0))
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);
		pw27(fpere(my_s[1]));
		continue;
	}
	/////////////
	if((my_s[0].CompareNoCase("pwPut_27_2") == 0)||(my_s[0].CompareNoCase("pwPut_27_3") == 0))
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);
		pw27_Tech(fpere(my_s[1]));
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("scReset")==0)
	{
		if(!my_s[1].IsEmpty()){prmdier(Errs); continue;}
		prmdi(direct);
		scReset();
		continue;
	}
	////////////
	if((my_s[0].CompareNoCase("pwPut_Ctr") == 0)||(my_s[0].CompareNoCase("pwPut_Ctr0") == 0))
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);
		pwCtr(fpere(my_s[1]));
		continue;
	}
	/////////////
	if((my_s[0].CompareNoCase("pwPut_Ctr2") == 0)||(my_s[0].CompareNoCase("pwPut_Ctr3") == 0))
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);
		pwCtr_Tech(fpere(my_s[1]));
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("pwPut_Ctr1") == 0)
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);
		pwCtr_rez_BVM(fpere(my_s[1]));
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("ptPut_U") == 0)
	{
		
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}

		prmdi(direct);
		ptPut_U((float)atof(my_s[1]));
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("ptPut_on") == 0)
	{	
		if((my_s[1].IsEmpty())|| (my_s[2].IsEmpty()) ||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		prmdi(direct);
		ptPut_on(fpere(my_s[1]), fpere(my_s[2]));
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("ptPut_off") == 0)
	{
		if((my_s[1].IsEmpty())|| (my_s[2].IsEmpty()) ||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		prmdi(direct);
		ptPut_off(fpere(my_s[1]), fpere(my_s[2]));
		continue;
	}
	//////////////
	if(my_s[0].CompareNoCase("ptGet_i0") == 0)
	{
		if((my_s[1].IsEmpty())|| (my_s[2].IsEmpty()) ||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		prmdi(direct);
		gruppa[0] = ptGet_i0(fpere(my_s[1]), fpere(my_s[2]));
		continue;
	}
	//////////////
	if(my_s[0].CompareNoCase("ptGet_u1") == 0)
	{
		if((my_s[1].IsEmpty())|| (my_s[2].IsEmpty()) ||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		prmdi(direct);
		gruppa[0] = ptGet_u1(fpere(my_s[1]), fpere(my_s[2]));
		continue;
	}
	//////////////
	if(my_s[0].CompareNoCase("ptGet_flg") == 0)
	{
		if(!my_s[1].IsEmpty()){prmdier(Errs); continue;}

		prmdi(direct);
		gruppa[0] = ptGet_flg();
		continue;
	}
	///////////
	//imPut_on(UINT MapSby, UINT Lin, UINT L, UINT k, UINT U, UINT Cnt);
	if(my_s[0].CompareNoCase("imPut_on") == 0)
	{
		if(my_s[1].IsEmpty() || my_s[2].IsEmpty() || my_s[3].IsEmpty() || my_s[4].IsEmpty() || (my_s[5].IsEmpty()) || (my_s[6].IsEmpty()) || (!my_s[7].IsEmpty()))
		{prmdier(Errs); continue;}
		
		/////////////////////
		prmdi(direct);
		

		imPut_on(fpere(my_s[1]), fpere(my_s[2]), fpere(my_s[3]), fpere(my_s[4]), fpere(my_s[5]), fpere(my_s[6]));
		continue;
	}
	///////////////
	if(my_s[0].CompareNoCase("imPut_off") == 0)
	{
		if(!my_s[1].IsEmpty()){prmdier(Errs); continue;}
		
		prmdi(direct);
		imPut_off();
		continue;
	}
	////////////////
	if(my_s[0].CompareNoCase("imGet_on") == 0)
	{
		if((my_s[1].IsEmpty())|| (my_s[2].IsEmpty()) ||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		prmdi(direct);
		imGet_on(fpere(my_s[1]), fpere(my_s[2]));
		continue;
	}
	////////////////
	if(my_s[0].CompareNoCase("imGet_off") == 0)
	{
		if(!my_s[1].IsEmpty()){prmdier(Errs); continue;}
		prmdi(direct);
		gruppa[0] = imGet_off();
		continue;
	}
	////////////////
	if(my_s[0].CompareNoCase("pko") == 0)
	{
		if((my_s[1].IsEmpty())|| (my_s[2].IsEmpty()) ||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		UINT rs_ch = fpere(my_s[2]);
		UINT tr_ch = fpere(my_s[1]);
		if(tr_ch > 0xF){prmdier(Errs); continue;}
		if((rs_ch != 0)&&(rs_ch != 1)&&(rs_ch != 2 )&&(rs_ch != 4)&&(rs_ch != 8)) {prmdier(Errs); continue;}
		prmdi(direct);
		pko(tr_ch, rs_ch, 1);
		continue;
	}
	//////////////////
	if(my_s[0].CompareNoCase("pkoSwitch") == 0)
	{
		if((my_s[1].IsEmpty())|| (my_s[2].IsEmpty()) ||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		UINT rs_ch = fpere(my_s[2]);
		UINT tr_ch = fpere(my_s[1]);
		if(tr_ch > 0xF){prmdier(Errs); continue;}
		if((rs_ch != 0)&&(rs_ch != 1)&&(rs_ch != 2 )&&(rs_ch != 4)&&(rs_ch != 8)) {prmdier(Errs); continue;}
		prmdi(direct);
		pko(tr_ch, rs_ch, 0);
		continue;
	}
	//////////////////
	if(my_s[0].CompareNoCase("mkslinInit") == 0)
	{
		if(my_s[1].IsEmpty() || my_s[2].IsEmpty() || my_s[3].IsEmpty() || my_s[4].IsEmpty() || (my_s[5].IsEmpty()) || (my_s[6].IsEmpty()))
		{prmdier(Errs); continue;}
		/////////////////////
		prmdi(direct);

		mkslinInit(fpere(my_s[1]), fpere(my_s[2]), fpere(my_s[3]), fpere(my_s[4]), fpere(my_s[5]), fpere(my_s[6]),
												   fpere(my_s[7]), fpere(my_s[8]), fpere(my_s[9]), fpere(my_s[10]));
		///??????????????????
		continue;
	}
	//////////////////
	if(my_s[0].CompareNoCase("Pause") == 0)
	{
		CString TextWin = "Для продолжения нажми кнопку ОК или клавишу Enter", 
				TextHead = "Приостанов";
		//////////
		CString tmp_pause = direct;
		CString my_s1[3] = {"","",""};
		tmp_pause.TrimLeft();

		///////////
		int bbb = 0, ccc = 0;
					
		bbb = tmp_pause.Find("(");
		ccc = tmp_pause.Find(")");
		if(ccc > bbb)
		{
			tmp_pause = tmp_pause.Mid(bbb+1, ccc-bbb-1);
			for(int rr = 0; rr<3; rr++)
			{
				bbb = tmp_pause.Find(",");
				if(bbb == -1)
				{
					my_s1[rr] = tmp_pause;
					break;
				}
				my_s1[rr] = tmp_pause.Left(bbb);
				tmp_pause.Delete(0, bbb+1);
				tmp_pause.TrimLeft();

			}
		}
		////////////////////////////
		UINT type_pause = 0;
		if(!my_s1[0].IsEmpty())
		{
			type_pause  = fpere(my_s1[0]);
			//////
			if(!my_s1[1].IsEmpty()) TextWin = my_s1[1];
			if(!my_s1[2].IsEmpty()) TextHead = my_s1[2];
			//////
		}
		/////////////////////////////////////////////
		switch(type_pause)
		{
		case 0: {type_pause =  MB_OK|MB_ICONINFORMATION; break;}
		case 1: {type_pause =  MB_YESNO|MB_ICONINFORMATION; break;}
		case 2: {type_pause =  MB_YESNOCANCEL|MB_ICONINFORMATION; break;}
		case 3: {type_pause =  MB_OKCANCEL|MB_ICONINFORMATION; break;}
		};


		int out = ::MessageBox(NULL, TextWin, TextHead, type_pause);
		switch(out)
		{
		case IDCANCEL: {gruppa[0]  = -1; break;}
		case IDNO: {gruppa[0]  = 0; break;}
		case IDYES:
		case IDOK:	{gruppa[0]  = 1; break;}		
		};

		//////////
		continue;
	}
	/////////////////////////////
	if(my_s[0].CompareNoCase("pwGet_U") == 0)
	{
		if(!my_s[1].IsEmpty())
		{prmdier(Errs); continue;}
		/////////////////////
		prmdi(direct);
		CString out_s;
		double vv = Get_Curr_Pit();
//		out_s.Format("#Напряжение: %.f, В",vv);
//		prmdi(out_s);
		gruppa[0]  = vv*1000;
	
		continue;
	}
	//////////////////////////////
	if(my_s[0].CompareNoCase("pwGet_I") == 0)
	{	
		if(!my_s[1].IsEmpty())
		{prmdier(Errs); continue;}
		/////////////////////
		prmdi(direct);
		CString out_s;
		double aa = Get_Curr_I();
		//out_s.Format("#Напряжение: %.f, В",vv);
		//prmdi(out_s);
		gruppa[0]  = aa*1000;
		continue;
	}
	/////////////////////////////////
	if(my_s[0].CompareNoCase("pwGet_P") == 0)
	{	
		if(!my_s[1].IsEmpty())
		{prmdier(Errs); continue;}
		/////////////////////
		prmdi(direct);
		CString out_s;
	//---	double aa = Get_Curr_I();
	//---	double vv = Get_Curr_Pit();
		//////
		union
		{
			float ff;
			UINT  UI;
		}uu;
		/////
	//---	uu.ff = (float)(aa*vv);
		uu.ff = (float)Get_Curr_P();
		//////
		if(uu.ff < 0) uu.ff = 0;
		//gruppa[0]  = (int)(aa*vv*1000);
		gruppa[0] = uu.UI;
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("hold") == 0)
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);
		hold(fpere(my_s[1]));
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("Mjr_On") == 0)
	{
		if(!my_s[1].IsEmpty()) {prmdier(Errs); continue;}
		prmdi(direct);
		Mjr_ON();
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("Mjr_Off") == 0)
	{
		if(!my_s[1].IsEmpty()) {prmdier(Errs); continue;}
		prmdi(direct);
		Mjr_OFF();
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("imAddR") == 0)
	{
		if(!my_s[1].IsEmpty()) {prmdier(Errs); continue;}
		prmdi(direct);
		Set_Rn();
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("Catch") == 0)
	{
		
		if(my_s[1].IsEmpty()){prmdi(direct); gruppa[0] = Catch_Get(); continue;}
		if(my_s[1].CompareNoCase("off") == 0){prmdi(direct); Catch_off(); continue;}

		BOOL p = FALSE, t = FALSE, w = FALSE, r = FALSE;
		UINT addr = 0;
		int aaa = -1;
		for(int rr = 1; rr < 6; rr++)
		{
			if(my_s[rr].Find('p') != -1) p = TRUE;
			if(my_s[rr].Find('t') != -1) t = TRUE;
			if(my_s[rr].Find('w') != -1) w = TRUE;
			if(my_s[rr].Find('r') != -1) r = TRUE;
			/*
			if(my_s[rr].CompareNoCase("p") == 0) p = TRUE;
			if(my_s[rr].CompareNoCase("t") == 0) t = TRUE;
			if(my_s[rr].CompareNoCase("w") == 0) w = TRUE;
			if(my_s[rr].CompareNoCase("r") == 0) r = TRUE;
			*/
			if(my_s[rr+1].IsEmpty()) 
			{	
				aaa = my_s[rr].Find("*");
				if(aaa != -1) my_s[rr].Delete(aaa, 1);
				
				addr = fpere("0x" + my_s[rr]); 
				addr = PtoF(addr);
				break;
			}
			//if((my_s[rr].GetLength()) > 1) {break;}
		}
		
		if(addr == 0){prmdier(Errs); continue;} 
		prmdi(direct);
		Catch_Set(p, t, w, r, addr);
		///////
		/*
		CString out_s;
		out_s.Format("0x%08X", addr);
		prmdi(out_s);
		*/
		/////////
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("TestPKO") == 0)
	{
		if(!my_s[1].IsEmpty()) {prmdier(Errs); continue;}
		prmdi(direct);
		//Test_Pko(hCom2, (void*)Print_4_PKO, "S:\\Host\\TPOTK\\"); //FIXME
		//"S:\\Host\\TPOTK\\"
		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("pkoGet") == 0)
	{
		if(!my_s[2].IsEmpty()) {prmdier(Errs); continue;}
		prmdi(direct);
		if(my_s[1].IsEmpty()) pkoGet(-1, gruppa);
		else pkoGet(fpere(my_s[1]), gruppa);

		continue;
	}
	/////////////
	if(my_s[0].CompareNoCase("pkoPut") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);

		pkoPut(fpere(my_s[1]), fpere("0x" + my_s[2]));

		continue;
	}
	////////////////////////////////////////////////////
	if(my_s[0].CompareNoCase("PCT") == 0)
	{
		prmdi(direct);
		tPrint(direct);
		continue;
	}
	////////////////////////////////////////////////////
	if(my_s[0].CompareNoCase("Beep") == 0)
	{
		if(my_s[1].IsEmpty()) {prmdier(Errs); continue;}
		prmdi(direct);
		myBeep(fpere(my_s[1]));
		continue;
	}
	////////////////////////////////////////////////////
	if(my_s[0].CompareNoCase("CSum") == 0)
	{
		if((my_s[1].IsEmpty()) || (my_s[2].IsEmpty()) || (my_s[3].IsEmpty()) || (!my_s[4].IsEmpty())) {prmdier(Errs); continue;}

		//int CSum_OPO(UINT adrs, UINT adre, UINT* sum, UINT start_sum, UINT crc32);
		if(CSum_OPO(fpere("0x"+my_s[1]), fpere("0x"+my_s[2]), gruppa, fpere("0x"+my_s[3]), /*1*/0))
		{
			prmdier(Errs); continue;
		}
		prmdi(direct);
		continue;
	}
	//////////////////
	extern void OnTypeT(CString s, CString out_string);
	if(my_s[0].CompareNoCase("TYPE") == 0)
	{
		if(my_s[1].IsEmpty())  {prmdier(Errs); continue;}
		CString out_type = "";
		out_type = direct;
		out_type.Replace(my_s[0], "");
		out_type.Replace(my_s[1], "");
		out_type.TrimLeft();
		int f_p = out_type.Find('"');
		if(f_p!=-1)out_type.Delete(f_p);
		f_p = out_type.ReverseFind('"');
		if(f_p!=-1)out_type.Delete(f_p);
		OnTypeT(my_s[1], out_type);
		
		continue;
	}
	//////////////////KIAV4U
	//////////////////
	if(my_s[0].CompareNoCase("tmGet_HW") == 0)
	{
		prmdi(direct);

		gruppa[0]=TM_Get();//телеметрия
		
		CString s;
		s.Format("#  0x%02X",gruppa[0]&0x7);
		prmdi(s);

		continue;
	}
	//////////////////
	if(my_s[0].CompareNoCase("spko") == 0)
	{
		if((my_s[1].IsEmpty())|| (!my_s[2].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}
		
		prmdi(direct);
		spko(sby);
		continue;
	}
	//////////////////
	if(my_s[0].CompareNoCase("spkoPut") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())||(my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для передачи
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		int colB=fpere(my_s[2]);//кол-во байт на передачу
		if(colB <= 0){prmdier(Errs); continue;}

		UINT buf[50];
		for(int k=0;k<((int)((colB-1)/4)+1);k++)//вычисление кол-ва UINT'ов, в которых содержатся данное кол-во байт для обмена
		{
			if(my_s[3+k].IsEmpty()) {prmdier(Errs); continue;}
			buf[k]=fpere(my_s[3+k]);//данные на передачу содержатся в строке дерективы в виде UINT'ов
		}

		prmdi(direct);

		int kol;
		kol=Put_spko(sby,colB,(UCHAR*)&buf[0]);
		if(kol==(-1))
		{
			prmdier("#  Ошибка обмена с СОМ-портом инструментальной машины");
			continue;
		}

		continue;
	}
	//////////////////
	if(my_s[0].CompareNoCase("spkoGet") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для вычитывания данных
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		int colB=fpere(my_s[2]);//кол-во байт, котрые необходимо вычитать
		
		prmdi(direct);
		int kol;
		kol=Get_spko(sby, colB,(UCHAR*)&gruppa[1]);//кол-во действительно вычитанных байт и сами данные
		if(kol==(-1))
		{
			prmdier("#  Ошибка обмена с СОМ-портом инструментальной машины");
			continue;
		}
		
		gruppa[0]=kol;//кол-во действительно вычитанных байт
		continue;
	}
	//////////////////
	if(my_s[0].CompareNoCase("sken0Put") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())||(my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для передачи
		if(sby > 0xF){prmdier(Errs); continue;}
//		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		int colbit=fpere(my_s[2]);//кол-во бит на передачу
		if(colbit <= 0){prmdier(Errs); continue;}

		UINT buf[50];
		for(int k=0;k<((int)((colbit-1)/32)+1);k++)//вычисление кол-ва UINT'ов, в которых содержатся данное кол-во бbт для обмена
		{
			if(my_s[3+k].IsEmpty()) {prmdier(Errs); continue;}
			buf[k]=fpere(my_s[3+k]);//данные на передачу содержатся в строке дерективы в виде UINT'ов
		}

		prmdi(direct);

		int kol;
		kol=Put_sken(sby,0,colbit,(UCHAR*)&buf[0]);
		if(kol==(-1))
		{
			prmdier("#  Ошибка обмена по каналу SKEN");
			continue;
		}

		continue;
	}

	//////////////////
	if(my_s[0].CompareNoCase("sken1Put") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())||(my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для передачи
		if(sby > 0xF){prmdier(Errs); continue;}
//		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		int colbit=fpere(my_s[2]);//кол-во бит на передачу
		if(colbit <= 0){prmdier(Errs); continue;}

		UINT buf[50];
		for(int k=0;k<((int)((colbit-1)/32)+1);k++)//вычисление кол-ва UINT'ов, в которых содержатся данное кол-во бbт для обмена
		{
			if(my_s[3+k].IsEmpty()) {prmdier(Errs); continue;}
			buf[k]=fpere(my_s[3+k]);//данные на передачу содержатся в строке дерективы в виде UINT'ов
		}

		prmdi(direct);

		int kol;
		kol=Put_sken(sby,1,colbit,(UCHAR*)&buf[0]);
		if(kol==(-1))
		{
			prmdier("#  Ошибка обмена по каналу SKEN");
			continue;
		}

		continue;
	}
	
	//////////////////
	if(my_s[0].CompareNoCase("sken0Get") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для вычитывания
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		int colbit=fpere(my_s[2]);//кол-во бит 
		if(colbit <= 0){prmdier(Errs); continue;}
		
		prmdi(direct);
		int kol;

		kol=Get_sken(sby,0,(UCHAR*)&gruppa[1]);//кол-во действительно вычитанных бит и сами данные
		if(kol==(-1))
		{
			prmdier("#  Ошибка обмена по каналу SKEN");
			continue;
		}
		
		gruppa[0]=kol;//кол-во действительно вычитанных бит
		continue;
	}
	
	//////////////////
	if(my_s[0].CompareNoCase("sken1Get") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для вычитывания
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		int colbit=fpere(my_s[2]);//кол-во бит 
		if(colbit <= 0){prmdier(Errs); continue;}
		
		prmdi(direct);
		int kol;

		kol=Get_sken(sby,1,(UCHAR*)&gruppa[1]);//кол-во действительно вычитанных бит и сами данные
		if(kol==(-1))
		{
			prmdier("#  Ошибка обмена по каналу SKEN");
			continue;
		}
		
		gruppa[0]=kol;//кол-во действительно вычитанных бит
		continue;
	}

	//////////////////
	if(my_s[0].CompareNoCase("sken0Clk") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//каналы для выдачи ТИ
		if(sby > 0xF){prmdier(Errs); continue;}
//		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		int colbit=fpere(my_s[2]);//кол-во ТИ
		if(colbit <= 0){prmdier(Errs); continue;}
		
		prmdi(direct);
		int kol;

		Clk_sken(sby,0,colbit);
		continue;
	}

	//////////////////
	if(my_s[0].CompareNoCase("sken1Clk") == 0)
	{
		if((my_s[1].IsEmpty())||(my_s[2].IsEmpty())) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//каналы для выдачи ТИ
		if(sby > 0xF){prmdier(Errs); continue;}
//		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		int colbit=fpere(my_s[2]);//кол-во ТИ 
		if(colbit <= 0){prmdier(Errs); continue;}
		
		prmdi(direct);
		int kol;

		Clk_sken(sby,1,colbit);
		continue;
	}
//////////////////////////////////////////////////////////////
	if(my_s[0].CompareNoCase("sken0test") == 0)
	{

		if(my_s[1].IsEmpty()) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для передачи
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		UINT buf[50],bufi[50];

		prmdi(direct);

		int colbit=64;
		buf[0]=0x01234567;
		buf[1]=0x89ABCDEF;
		gruppa[1]=0;
		gruppa[2]=0;

		int kol;
		kol=Test_sken(sby,0,colbit,(UCHAR*)&buf[0],(UCHAR*)&gruppa[1]);
		if(kol==(-1))
		{
			prmdier("#  ОШИБКА обмена по каналу SKEN");
			continue;
		}

		if((gruppa[1]!=0x01234567)||(gruppa[2]!=0x89ABCDEF))
		{
			prmdi("#ОШИБКА, при проверке канала SKEN");
			gruppa[0]=1;
		}
		else
		{
			prmdi("#Канал SKEN проверен, ошибок нет");
			gruppa[0]=0;
		}

		continue;
	}


//////////////////////////////////////////////////////////////
	if(my_s[0].CompareNoCase("sken1test") == 0)
	{

		if(my_s[1].IsEmpty()) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для передачи
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		UINT buf[50],bufi[50];

		prmdi(direct);

		int colbit=64;
		buf[0]=0x01234567;
		buf[1]=0x89ABCDEF;
		gruppa[1]=0;
		gruppa[2]=0;

		int kol;
		kol=Test_sken(sby,1,colbit,(UCHAR*)&buf[0],(UCHAR*)&gruppa[1]);
		if(kol==(-1))
		{
			prmdier("#  ОШИБКА обмена по каналу SKEN");
			continue;
		}

		if((gruppa[1]!=0x01234567)||(gruppa[2]!=0x89ABCDEF))
		{
			prmdi("#ОШИБКА, при проверке канала SKEN");
			gruppa[0]=1;
		}
		else
		{
			prmdi("#Канал SKEN проверен, ошибок нет");
			gruppa[0]=0;
		}

		continue;
	}

	//////////////////
	if(my_s[0].CompareNoCase("Tpko") == 0)
	{
		if(my_s[1].IsEmpty()) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для передачи
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		UINT buf[50];
		int kol,colbyte;
		
		colbyte=8;
		buf[0]=0x01234567;
		buf[1]=0x89ABCDEF;

		prmdi(direct);

		kol=Tput_pko(sby,colbyte,(UCHAR*)&buf[0]);
		if(kol==(-1))
		{
			prmdier("#  ОШИБКА обмена с СОМ-портом инструментальной машины");
			continue;
		}

		buf[0]=0;
		buf[1]=0;

		kol=Tget_pko(sby,8,(UCHAR*)&buf[0]);
		if(kol==(-1))
		{
			prmdier("#  ОШИБКА обмена с СОМ-портом инструментальной машины");
			continue;
		}

		if((buf[0]!=0x01234567)||(buf[1]!=0x89ABCDEF))
		{
			prmdi("#ОШИБКА, при проверке инструментального канала");
			gruppa[0]=1;
		}
		else
		{
			prmdi("#Инструментальный канал проверен, ошибок нет");
			gruppa[0]=0;
		}

		continue;
	}

	//////////////////
	if(my_s[0].CompareNoCase("Tspko") == 0)
	{
		if(my_s[1].IsEmpty()) {prmdier(Errs); continue;}

		UINT sby = fpere(my_s[1]);//канал для передачи
		if(sby > 0xF){prmdier(Errs); continue;}
		if((sby != 0)&&(sby != 1)&&(sby != 2 )&&(sby != 4)&&(sby != 8)) {prmdier(Errs); continue;}

		UINT buf[50];
		int kol,colbyte;
		
		colbyte=8;
		buf[0]=0x01234567;
		buf[1]=0x89ABCDEF;

		prmdi(direct);

		kol=Put_spko(sby,colbyte,(UCHAR*)&buf[0]);
		if(kol==(-1))
		{
			prmdier("#  ОШИБКА обмена с СОМ-портом инструментальной машины");
			continue;
		}

		buf[0]=0;
		buf[1]=0;

		kol=Get_spko(sby,8,(UCHAR*)&buf[0]);
		if(kol==(-1))
		{
			prmdier("#  ОШИБКА обмена с СОМ-портом инструментальной машины");
			continue;
		}

		if((buf[0]!=0x01234567)||(buf[1]!=0x89ABCDEF))
		{
			prmdi("#ОШИБКА, при проверке специального последовательного канала");
			gruppa[0]=1;
		}
		else
		{
			prmdi("#Специальный последовательный канал проверен, ошибок нет");
			gruppa[0]=0;
		}

		continue;
	}
//////////////////
	if(my_s[0].CompareNoCase("TLA48") == 0)
	{
		prmdi(direct);
		gruppa[0]=Test_LA48();
	
		continue;
	}
////////////////////
	if(my_s[0].CompareNoCase("mcSwitch") == 0)
	{
		if((my_s[1].IsEmpty())|| (my_s[2].IsEmpty()) ||(!my_s[3].IsEmpty())) {prmdier(Errs); continue;}

		UINT vectmc1 = fpere(my_s[2]);
		UINT vectmc0 = fpere(my_s[1]);
		if((vectmc0 > 0xFF)||(vectmc1 > 0xFF)){prmdier(Errs); continue;}
		prmdi(direct);

		if((Stend_Type != KIABVM)&&(Stend_Type != KIABVMm)) continue;

		mcSwitch(vectmc0, vectmc1);
		continue;
	}
////////////////////
int kol_w = 0;
	if(my_s[0].CompareNoCase("mcbcSend") == 0)
	{	
		UINT  Data_In[32];
		UINT  Data_Out[34];
				
		if(my_s[1].IsEmpty() || my_s[2].IsEmpty()) {prmdier(Errs); continue;}
		if(fpere(my_s[1]) & 0xEE) {prmdier(Errs); continue;}
		
		prmdi(direct);
		
		int yy;
		for(yy = 0; !my_s[yy+3].IsEmpty(); yy++)
		{
			if(yy==32)break;
			Data_In[yy] = fpere(my_s[yy+3]);
		}

		mcbcMsg(fpere(my_s[1]), fpere(my_s[2]), Data_In, Data_Out);

		for(yy = 0; yy<34; yy++) gruppa[yy] = Data_Out[yy];
		
		
		continue;
	}
////////////////////
////////////////////
////////////////////////////////////////////////////
	if(my_s[0].CompareNoCase("mcrtPut") == 0)
	{
		UINT  Data_In[32];
		
		if(my_s[1].IsEmpty() || my_s[2].IsEmpty()) {prmdier(Errs); continue;}
		if(fpere(my_s[1]) & 0xEE) {prmdier(Errs); continue;}

		prmdi(direct);

		for(int yy = 0; !my_s[yy+3].IsEmpty(); yy++)
		{
			if(yy==32)break;
			Data_In[yy] = fpere(my_s[yy+3]);
		}
		
		////
		mcrtMsg_Put(fpere(my_s[1]), fpere(my_s[2]), Data_In);
		////
		
		continue;
	}
////////////////////////////////////////////////////
	if(my_s[0].CompareNoCase("mcrtGet") == 0)
	{
		UINT  Data_Out[34];

		if(my_s[1].IsEmpty()) {prmdier(Errs); continue;}
		if(fpere(my_s[1]) & 0xEE) {prmdier(Errs); continue;}

		prmdi(direct);
		UINT mc = fpere(my_s[1]);
		mcrtMsg_Get(mc, 0, ((mc>>21)&0x1F), Data_Out);

		for(int yy = 0; yy<34; yy++) gruppa[yy] = Data_Out[yy];
		
				
		continue;
	}
////////////////////////////////////////////////////
	if(my_s[0].CompareNoCase("MV_Enable") == 0)
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		
			prmdi(direct);
			MV_Enable(fpere(my_s[1]));
		
		continue;
	}
////////////////////////////////////////////////////
//-------------------- TMP 16.16.08 ---------------
if(my_s[0].CompareNoCase("pwPut_27Off") == 0)
	{
		if((my_s[1].IsEmpty())||(!my_s[2].IsEmpty())) {prmdier(Errs); continue;}
		prmdi(direct);
		t_pw27(fpere(my_s[1]));
		continue;
	}
//-------------------------------------------------
///////////////////////////////////////////////////
#endif