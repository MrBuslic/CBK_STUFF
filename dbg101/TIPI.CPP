#include "stdafx.h"
extern UCHAR FORMAT;
extern void prmdi(CString);
extern UCHAR bufprPKO[];

CString S;
extern UCHAR bufpr[];
unsigned char bufc[1000];
extern int nn,uu;
extern UINT fpere(CString str);
int k; //global'nie peremennie, svyaz'dvuh funkciy
void	Inbufpr(int n);
////////////////////////////////

int kolvo(CString stroka)
{
int n;
			stroka.SetAt(0,' ');
			stroka.TrimLeft();stroka.TrimRight();

//////////!!!!!!!!!!!!!!!!!!!!!!!		
			n=fpere(stroka); if(n==0) n=1;

			n=n*uu;
			nn=n;

return n;

}
///////////////////////////////////////
int format(CString st)
{
			if((st.Find('i')!=(-1)) || (st.Find('I')!=(-1)))
			{
				FORMAT='I';
				uu=4;
			}
			if((st.Find('x')!=(-1)) || (st.Find('X')!=(-1)))
				FORMAT='X';
			if((st.Find('d')!=(-1)) || (st.Find('D')!=(-1)))
				FORMAT='D';
			if((st.Find('u')!=(-1)) || (st.Find('U')!=(-1)))
				FORMAT='U';
			if((st.Find('f')!=(-1)) || (st.Find('F')!=(-1)))
				FORMAT='F';
			if((st.Find('g')!=(-1)) || (st.Find('G')!=(-1)))
			{
				FORMAT='G';
				uu=8;
			}

			if((st.Find('b')!=(-1)) || (st.Find('B')!=(-1)))
				uu=1;
			if((st.Find('h')!=(-1)) || (st.Find('H')!=(-1)))
				uu=2;
			if((st.Find('w')!=(-1)) || (st.Find('W')!=(-1)))
				uu=4;

return 1;
}
///////////////////////////////////////
int perevod(UINT adr,UINT mn)
{
 int kl,q;
 char l1,h1;

	kl=mn;
//////////////////////////////
 union { unsigned char simb;
	     struct { int l:4;
		          int h:4;
				} hh;
       } cod;
//////////////////////////////
 for (int r=0;r<kl;r++)
      {
       l1=bufpr[1+r*2];
       h1=bufpr[1+r*2+1];

       if (l1=='1') cod.hh.l=1;
       if (l1=='2') cod.hh.l=2;
       if (l1=='3') cod.hh.l=3;
       if (l1=='4') cod.hh.l=4;
       if (l1=='5') cod.hh.l=5;
       if (l1=='6') cod.hh.l=6;
       if (l1=='7') cod.hh.l=7;
       if (l1=='8') cod.hh.l=8;
       if (l1=='9') cod.hh.l=9;
       if (l1=='0') cod.hh.l=0;
       if ((l1=='a')||(l1=='A')) cod.hh.l=10;
       if ((l1=='b')||(l1=='B')) cod.hh.l=11;
	   if ((l1=='c')||(l1=='C')) cod.hh.l=12;
	   if ((l1=='d')||(l1=='D')) cod.hh.l=13;
	   if ((l1=='e')||(l1=='E')) cod.hh.l=14;
	   if ((l1=='f')||(l1=='F')) cod.hh.l=15;
       
       if (h1=='1') cod.hh.h=1;
       if (h1=='2') cod.hh.h=2;
       if (h1=='3') cod.hh.h=3;
       if (h1=='4') cod.hh.h=4;
       if (h1=='5') cod.hh.h=5;
       if (h1=='6') cod.hh.h=6;
       if (h1=='7') cod.hh.h=7;
       if (h1=='8') cod.hh.h=8;
       if (h1=='9') cod.hh.h=9;
       if (h1=='0') cod.hh.h=0;
       if ((h1=='a')||(h1=='A')) cod.hh.h=10;
       if ((h1=='b')||(h1=='B')) cod.hh.h=11;
	   if ((h1=='c')||(h1=='C')) cod.hh.h=12;
	   if ((h1=='d')||(h1=='D')) cod.hh.h=13;
	   if ((h1=='e')||(h1=='E')) cod.hh.h=14;
	   if ((h1=='f')||(h1=='F')) cod.hh.h=15;

          bufc[r]=cod.simb;
      }

///////////////////////////////////////////////////
  if ((FORMAT=='D')&&(uu==1))
       {
	///////////////////////////////
	union {  char simb;
		     unsigned char izbufc;
	      } dznak1;
	///////////////////////////////
      for( q=0;q<kl;q++)
	    {
	       dznak1.izbufc=bufc[q];
		   S.Format("#%08X \t %d ",adr+(q*uu),dznak1.simb);
		   prmdi(S);

	    }

       }

////////////////////////////////////////////////////
  if ((FORMAT=='U')&&(uu==1))
       {
	///////////////////////////////
	union {  unsigned char simb;
		     unsigned char izbufc;
	      } dbezznak1;
	///////////////////////////////
      for( q=0;q<kl;q++)
	    {
	       dbezznak1.izbufc=bufc[q];
		   S.Format("#%08X \t %u ",adr+(q*uu),dbezznak1.simb);
		   prmdi(S);

	    }

       }
////////////////////////////////////////////////////
    if ((FORMAT=='X')&&(uu==1))
       {
	///////////////////////////////
	union {  unsigned char simb;
		     unsigned char izbufc;
	      } dbezznak1;
	///////////////////////////////
      for( q=0;q<kl;q++)
	    {
	       dbezznak1.izbufc=bufc[q];
		   S.Format("#%08X \t 0x%02X ",adr+(q*uu),dbezznak1.simb);
		   prmdi(S);

	    }

       }
////////////////////////////////////////////////////

  if ((FORMAT=='D')&&(uu==2))
       {
	///////////////////////////////
	union {   unsigned char izbufc[2];
		      short simb;
	      } dznak2;
	///////////////////////////////
      for( q=0;q<(kl/uu);q++)
	    {
	       dznak2.izbufc[0]=bufc[2*q];
	       dznak2.izbufc[1]=bufc[2*q+1];
		   S.Format("#%08X \t %d ",adr+(q*uu),dznak2.simb);
		   prmdi(S);

	    }

       }
////////////////////////////////////////////////////
  if ((FORMAT=='U')&&(uu==2))
       {
	///////////////////////////////
	union {   unsigned char izbufc[2];
		      unsigned short simb;
	      } dbezznak2;
	///////////////////////////////
      for( q=0;q<(kl/uu);q++)
	    {
	       dbezznak2.izbufc[0]=bufc[2*q];
	       dbezznak2.izbufc[1]=bufc[2*q+1];

		   S.Format("#%08X \t %u ",adr+(q*uu),dbezznak2.simb);
		   prmdi(S);


	    }

       }

////////////////////////////////////////////////////
  if ((FORMAT=='X')&&(uu==2))
       {
	///////////////////////////////
	union {   unsigned char izbufc[2];
		      unsigned short simb;
	      } dbezznak2;
	///////////////////////////////
      for( q=0;q<(kl/uu);q++)
	    {
	       dbezznak2.izbufc[0]=bufc[2*q];
	       dbezznak2.izbufc[1]=bufc[2*q+1];
		   S.Format("#%08X \t 0x%04X ",adr+(q*uu),dbezznak2.simb);
		   prmdi(S);


	    }

       }

////////////////////////////////////////////////////
  if ((FORMAT=='D')&&(uu==4))
       {
	///////////////////////////////
	union {   unsigned char izbufc[4];
    		  long simb;
	      } dznak4;
	///////////////////////////////
      for( q=0;q<(kl/uu);q++)
	    {
	       dznak4.izbufc[0]=bufc[4*q];
	       dznak4.izbufc[1]=bufc[4*q+1];
	       dznak4.izbufc[2]=bufc[4*q+2];
	       dznak4.izbufc[3]=bufc[4*q+3];
		   S.Format("#%08X \t %d ",adr+(q*uu),dznak4.simb);
		   prmdi(S);

	    }

       }
////////////////////////////////////////////////////
  if ((FORMAT=='U')&&(uu==4))
       {
	///////////////////////////////
	union {   unsigned char izbufc[4];
	    	  unsigned long simb;
	      } dbezznak4;
	///////////////////////////////
      for( q=0;q<(kl/uu);q++)
	    {
	       dbezznak4.izbufc[0]=bufc[4*q];
	       dbezznak4.izbufc[1]=bufc[4*q+1];
	       dbezznak4.izbufc[2]=bufc[4*q+2];
	       dbezznak4.izbufc[3]=bufc[4*q+3];
		   S.Format("#%08X \t %u ",adr+(q*uu),dbezznak4.simb);
		   prmdi(S);

	    }

       }
////////////////////////////////////////////////////
  if ((FORMAT=='F')&&(uu==4))
       {
	     double datd;
	///////////////////////////////
	union {   unsigned char izbufc[4];
		      float simb;
	      } float4;
	///////////////////////////////
      for( q=0;q<(kl/uu);q++)
	    {
	       float4.izbufc[0]=bufc[4*q];
	       float4.izbufc[1]=bufc[4*q+1];
	       float4.izbufc[2]=bufc[4*q+2];
	       float4.izbufc[3]=bufc[4*q+3];

		   datd=(double)float4.simb;
		   S.Format("#%08X \t %e ",adr+(q*uu),datd);
		   prmdi(S);


	    }

       }
////////////////////////////////////////////////////
  if ((FORMAT=='X')&&(uu==4))
       {
//	     double datd;
	///////////////////////////////
	union {   unsigned char izbufc[4];
		      UINT simb;
	      } float4;
	///////////////////////////////
      for( q=0;q<(kl/uu);q++)
	    {
	       float4.izbufc[0]=bufc[4*q];
	       float4.izbufc[1]=bufc[4*q+1];
	       float4.izbufc[2]=bufc[4*q+2];
	       float4.izbufc[3]=bufc[4*q+3];

		   S.Format("#%08X \t 0x%08X ",adr+(q*uu),float4.simb);
		   prmdi(S);


	    }

       }
////////////////////////////////////////////////////
  if ((FORMAT=='G')&&(uu==8))
       {
	///////////////////////////////
	union {   unsigned char izbufc[8];
			  UINT aa[2];
		      double simb;
	      } double8;
	///////////////////////////////
      for( q=0;q<(kl/uu);q++)
	    {
	       double8.izbufc[0]=bufc[8*q];
	       double8.izbufc[1]=bufc[8*q+1];
	       double8.izbufc[2]=bufc[8*q+2];
	       double8.izbufc[3]=bufc[8*q+3];
	       double8.izbufc[4]=bufc[8*q+4];
	       double8.izbufc[5]=bufc[8*q+5];
	       double8.izbufc[6]=bufc[8*q+6];
	       double8.izbufc[7]=bufc[8*q+7];
		   S.Format("#%08X \t %.18g ",adr+(q*uu),double8.simb);
		   prmdi(S);
	    }

       }


	 return kl;
}

///////////////////////////////////////

//////////////////////
// перевод из bufprPKO[] в bufpr[] 
void	Inbufpr(int n)
{
	CString chs;
	int i,j;
	bufpr[0]='+';
	for(i=0,j=1;i<n;i++)
	{
		chs.Format("%02x",bufprPKO[i]); 
		chs.MakeUpper();
		bufpr[j]=chs.GetAt(1); j++;
		bufpr[j]=chs.GetAt(0); j++;
	}
}
/////////////////////////////////////////////////////////