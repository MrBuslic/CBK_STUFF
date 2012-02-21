#include "stdafx.h"

extern HWND m_W;
extern UCHAR bufpr[], bufper[];
extern UINT mul_ind[];





/* ELF Header (32-bit implementations) */

typedef struct {
  UCHAR	e_ident[16];		/* ELF "magic number" */
  USHORT e_type;		/* Identifies object file type */
  USHORT	e_machine;		/* Specifies required architecture */
  UINT	e_version;		/* Identifies object file version */
  UINT	e_entry;		/* Entry point virtual address */
  UINT	e_phoff;		/* Program header table file offset */
  UINT	e_shoff;		/* Section header table file offset */
  UINT	e_flags;		/* Processor-specific flags */
  USHORT	e_ehsize;		/* ELF header size in bytes */
  USHORT	e_phentsize;		/* Program header table entry size */
  USHORT	e_phnum;		/* Program header table entry count */
  USHORT	e_shentsize;		/* Section header table entry size */
  USHORT	e_shnum;		/* Section header table entry count */
  USHORT	e_shstrndx;		/* Section header string table index */
} Elf32_External_Ehdr;

typedef struct {
	UINT	n_strx;	// смещение в stabst
	UCHAR	n_type;	// тип
	UCHAR	n_other;	// =0
	USHORT	n_desc;	// обычно - номер строки
	UINT	n_value;	//  обычно - адрес
}Elf32_stab;

/* Program header */

//typedef struct {
//  UINT	p_type;		/* Identifies program segment type */
//  UINT	p_offset;		/* Segment file offset */
//  UINT	p_vaddr;		/* Segment virtual address */
//  UINT	p_paddr;		/* Segment physical address */
//  UINT	p_filesz;		/* Segment size in file */
//  UINT	p_memsz;		/* Segment size in memory */
//  UINT	p_flags;		/* Segment flags */
//  UINT	p_align;		/* Segment alignment, file & memory */
//} Elf32_External_Phdr;

/* Section header */

typedef struct {
  UINT	sh_name;		/* Section name, index in string tbl */
  UINT	sh_type;		/* Type of section */
  UINT	sh_flags;		/* Miscellaneous section attributes */
  UINT	sh_addr;		/* Section virtual addr at execution */
  UINT	sh_offset;		/* Section file offset */
  UINT	sh_size;		/* Size of section in bytes */
  UINT	sh_link;		/* Index of another section */
  UINT	sh_info;		/* Additional section information */
  UINT	sh_addralign;	/* Section alignment */
  UINT	sh_entsize;		/* Entry size if section holds table */
} Elf32_External_Shdr;


/* Symbol table entry */

typedef struct {
  UINT	st_name;		/* Symbol name, index in string tbl */
  UINT	st_value;		/* Value of the symbol */
  UINT	st_size;		/* Associated symbol size */
  UCHAR	st_info;		/* Type and binding attributes */
  UCHAR	st_other;		/* No defined meaning, 0 */
  USHORT	st_shndx;		/* Associated section index */
} Elf32_External_Sym;

typedef struct _lrom{
	CString *rom;
	UINT start;
	UINT ftext;
	UINT etext;
	UINT fdata;
	UINT edata;
	UINT fbss;
	UINT end;
	Elf32_stab* pstab;
	UINT lstab;
	UCHAR* pstabst;
	UINT lstabst;
	Elf32_External_Sym* psym;
	UINT lsym;
	UCHAR* pstrtab;
	UINT lstrtab;


}Srom;
extern UCHAR bufch[];
extern int WBufCom(UINT adr, int len, UCHAR *buf);
extern CString name_regs_st[];
extern CString name_regs[];
extern CString name_fregs[];
extern UINT adr_mail;
extern UINT adr_regs;
extern UINT adr_pc;
extern UINT adr_cause;
extern UINT adr_fregs;
extern UINT adr_contact;
extern UINT ReadWord(UINT adr);
extern UINT adr_maila;
extern UINT adr_maill;

extern Srom lrom[];
extern void prmdi(CString str);
extern UINT fpere(CString str);
extern void prmdier(CString str);
//extern void prsoob(CString str);
int AdrFromIdent(CString im, UINT &adr,CString& e_im);
int DiapFromAdrRom(int ind, UINT adr,UINT& adr_n,UINT& adr_k);
int OnFindDiap(UINT adr,UINT &adr_ns,UINT& adr_ks);
int NomToAdrRom(int ind, CString str, UINT& adr);
int NomToAdr( CString str, UINT& adr);
int LoadObj(int i,CString name);
 Elf32_External_Ehdr headf;
 	Elf32_External_Shdr* pShdr;
extern UINT mul_tip[];
int last_ind=0;
CString last_file="", last_select="";
int FindIncludeSym(int ind, CString str);
int AttachObj(int i,CString name);
int AdrFromSymAbc(int ind, CString str, UINT& adr);
int FindLocalSym(int ind, CString str, UINT& adr);
int LineFromAdr(UINT adr, CString &str);
int LineFromAdrRom(int ind, UINT adr,CString& str);
int NomToAdrRom(int ind, UINT adr,CString& str);
int AdrFromSymRom(int ind, CString str, UINT& adr);
int MetFromAdr(UINT adr, CString &str);
int last_nom;
int MetFromAdrRom(int ind, CString &str, UINT adr);
int FindInclude(int ind, CString str, UINT& adr);
int FunFromAdrRom(int ind, UINT adr,CString& str,int& ost,
				 Elf32_stab*& pstab,UCHAR* &pstabs );
void Slesh(CString &str);

/////////////////////////////////////////////////////////////
/// Подключение .о файла к .rom, i-индекс в таблице,
/// name-полное имя .rom-файла
int AttachObj(int i,CString name)
{
	CString otl,out1, namob, str1;
		CFile file;
	UINT lt,adrs;
	
		UCHAR sn[200];

	namob=name;
	if(!file.Open(namob,
		CFile::modeRead|CFile::typeBinary, NULL))
	{
		out1.Format("# Ошибка открытия файла %s",namob);
		prmdier(out1);
		  return(1);
	}
	UCHAR forELF[6];

	file.Read(&forELF,4);
		if((forELF[1]!='E')||(forELF[2]!='L')
			||(forELF[3]!='F'))
		{
			file.Close();
			prmdier("#  этот файл не объектный");
			return(1);
		}
	 file.Seek(0, CFile::begin);	//
			file.Read(&headf,sizeof(Elf32_External_Ehdr));
	 pShdr=(Elf32_External_Shdr*)calloc(headf.e_shnum, headf.e_shentsize);
		lrom[i].start=headf.e_entry;	// entry point


	 // чтение заголовков секций
	 file.Seek(headf.e_shoff, CFile::begin);	// start Section Header Table
	 file.Read(pShdr,headf.e_shnum * headf.e_shentsize);
	file.Seek((pShdr+headf.e_shstrndx)->sh_offset, CFile::begin);	// start Section Names
	 file.Read(&sn[0],(pShdr+headf.e_shstrndx)->sh_size);
	 for(USHORT is=1; is< headf.e_shnum; is++)
	 {
		 	str1=(const unsigned  char*)(&sn[(pShdr+is)->sh_name]);
	////////////////////////////////////
			if(str1==".text")
			{
			if((pShdr+is)->sh_size==0) continue;
				file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			lrom[i].ftext=(pShdr+is)->sh_addr;
			lrom[i].etext=lrom[i].ftext+(pShdr+is)->sh_size;
			lt=lrom[i].etext-lrom[i].ftext;	
		adrs=lrom[i].ftext;
			}
///////////////////////////////////////////
///////////////////////////////////////////
			if(str1==".stab")
			{
		
			lrom[i].pstab=(Elf32_stab*)malloc((pShdr+is)->sh_size);
			if(lrom[i].pstab==NULL)
			{
				prmdier("# Не хватает памяти РС для загрузки отладочной информации");
				prmdier("# если есть загруженные приложения, закройте их ");
				lrom[i].rom=0;file.Close(); return(1);
			}
			file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			file.Read((UCHAR*)lrom[i].pstab,(pShdr+is)->sh_size);
			lrom[i].lstab=(pShdr+is)->sh_size;
			continue;
			}

			if(str1==".stabstr")
			{
		
			lrom[i].pstabst=(UCHAR*)malloc((pShdr+is)->sh_size);
			if(lrom[i].pstabst==NULL)
			{
				prmdier("# Не хватает памяти РС для загрузки отладочной информации");
				prmdier("# если есть загруженные приложения, закройте их ");
				lrom[i].rom=0;file.Close();return(1);
			}
			file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			file.Read((UCHAR*)lrom[i].pstabst,(pShdr+is)->sh_size);
			lrom[i].lstabst=(pShdr+is)->sh_size;
			continue;
			}

			if(str1==".symtab")
			{
		
			lrom[i].psym=(Elf32_External_Sym*)malloc((pShdr+is)->sh_size);
			if(lrom[i].psym==NULL)
			{
				prmdier("# Не хватает памяти РС для загрузки отладочной информации");
				prmdier("# если есть загруженные приложения, закройте их ");
				lrom[i].rom=0;file.Close();return(1);
			}
			file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			file.Read((UCHAR*)lrom[i].psym,(pShdr+is)->sh_size);
			lrom[i].lsym=(pShdr+is)->sh_size;
			continue;
			}

			if(str1==".strtab")
			{
		
			lrom[i].pstrtab=(UCHAR*)malloc((pShdr+is)->sh_size);
			if(lrom[i].pstrtab==NULL)
			{
				prmdier("# Не хватает памяти РС для загрузки отладочной информации");
				prmdier("# если есть загруженные приложения, закройте их ");
				lrom[i].rom=0;file.Close();return(1);
			}
			file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			file.Read((UCHAR*)lrom[i].pstrtab,(pShdr+is)->sh_size);
			lrom[i].lstrtab=(pShdr+is)->sh_size;
			continue;
			}
	 }
	free(pShdr);
	 return (0);
}


///////////////////////////////////////////////////////////////////////////
int LoadObj(int i,CString name)
{
	CString otl,out1, namob, str1;
		CFile file;
	UINT a,lt,adrs,len;
	int b;
		UCHAR sn[200];
		int kolp;
	CWaitCursor m7;

	namob=name;
	if(!file.Open(namob,
		CFile::modeRead|CFile::typeBinary, NULL))
	{
		out1.Format("# Ошибка открытия файла %s",namob);
		prmdier(out1);
		  return(1);
	}
/////////////////////////
	UCHAR forELF[6];

	file.Read(&forELF,4);
		if((forELF[1]!='E')||(forELF[2]!='L')
			||(forELF[3]!='F'))
		{
			file.Close();
			prmdier("#  этот файл не объектный");
			return(1);
		}
	 file.Seek(0, CFile::begin);	//
////////////////////////////////
	file.Read(&headf,sizeof(Elf32_External_Ehdr));
	 pShdr=(Elf32_External_Shdr*)calloc(headf.e_shnum, headf.e_shentsize);
		lrom[i].start=headf.e_entry;	// entry point

	 // чтение заголовков секций
	 file.Seek(headf.e_shoff, CFile::begin);	// start Section Header Table
	 file.Read(pShdr,headf.e_shnum * headf.e_shentsize);
	file.Seek((pShdr+headf.e_shstrndx)->sh_offset, CFile::begin);	// start Section Names
	 file.Read(&sn[0],(pShdr+headf.e_shstrndx)->sh_size);
	 for(USHORT is=1; is< headf.e_shnum; is++)
	 {
		 	str1=(const unsigned  char*)(&sn[(pShdr+is)->sh_name]);
	////////////////////////////////////
			if(str1==".text")
			{
			if((pShdr+is)->sh_size==0) continue;
			otl.Format("# секция .text: %X-%X: %d байт",
				(pShdr+is)->sh_addr,(pShdr+is)->sh_addr+(pShdr+is)->sh_size,
				(pShdr+is)->sh_size);
			prmdi(otl);
				file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			lrom[i].ftext=(pShdr+is)->sh_addr;
			lrom[i].etext=lrom[i].ftext+(pShdr+is)->sh_size;
			lt=lrom[i].etext-lrom[i].ftext;	
		adrs=lrom[i].ftext;
		for(kolp=1;lt!=0;kolp++)
		{
		if(lt>512) { len=512; lt=lt-512;}
		else { len=lt; lt=0;}
		a=file.Read(bufch,len);
		if(a<len)
		{
		out1.Format("# Ошибка в задании размеров секций; text");
		prmdier(out1);lrom[i].rom=0; 
		file.Close(); return(1);
		}
		
		b=WBufCom(adrs,len,bufch);
		
		if(b)
			{
			file.Close(); lrom[i].rom=0; return(1);
	
			}
		adrs=adrs+len;
		}
			continue;
			}
///////////////////////////////////////////////////////////////
			if(str1==".data")
			{
			if((pShdr+is)->sh_size==0) continue;
			otl.Format("# секция .data: %X-%X: %d байт",
				(pShdr+is)->sh_addr,(pShdr+is)->sh_addr+(pShdr+is)->sh_size,
				(pShdr+is)->sh_size);
			prmdi(otl);
				file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			lrom[i].fdata=(pShdr+is)->sh_addr;
			lrom[i].edata=lrom[i].fdata+(pShdr+is)->sh_size;
			lt=lrom[i].edata-lrom[i].fdata;	
		adrs=lrom[i].fdata;
		for(kolp=1;lt!=0;kolp++)
		{
		if(lt>512) { len=512; lt=lt-512;}
		else { len=lt; lt=0;}
		a=file.Read(bufch,len);
		if(a<len)
		{
		out1.Format("# Ошибка в задании размеров секций; data");
		prmdier(out1);lrom[i].rom=0; 
		file.Close(); return(1);
		}
		
		b=WBufCom(adrs,len,bufch);
			if(b)
			{
			file.Close(); lrom[i].rom=0; return(1);
	
			}
		adrs=adrs+len;
		}
			continue;
			}
///////////////////////////////////////////////////////////////
			if((str1==".rodata")||(str1==".sdata")
				||(str1==".rodata1")||(str1==".data1"))
			{
			if((pShdr+is)->sh_size==0) continue;
			otl.Format("# секция %s: %X-%X: %d байт",str1,
				(pShdr+is)->sh_addr,(pShdr+is)->sh_addr+(pShdr+is)->sh_size,
				(pShdr+is)->sh_size);
			prmdi(otl);
				file.Seek((pShdr+is)->sh_offset, CFile::begin);	
		lt=(pShdr+is)->sh_size;
		adrs=(pShdr+is)->sh_addr;
		for(kolp=1;lt!=0;kolp++)
		{

		if(lt>512) { len=512; lt=lt-512;}
		else { len=lt; lt=0;}
		a=file.Read(bufch,len);
		if(a<len)
		{
		out1.Format("# Ошибка в задании размеров секций: %s",str1);
		prmdier(out1);lrom[i].rom=0; 
		file.Close(); return(1);
		}
		
		b=WBufCom(adrs,len,bufch);
			if(b)
			{
			file.Close(); lrom[i].rom=0; return(1);
	
			}
		adrs=adrs+len;
		}
			continue;
			}
///////////////////////////////////////////////////////////////
			if((str1==".lit4")||(str1==".lit8"))
			{
			if((pShdr+is)->sh_size==0) continue;
			otl.Format("# секция %s: %X-%X: %d байт",str1,
				(pShdr+is)->sh_addr,(pShdr+is)->sh_addr+(pShdr+is)->sh_size,
				(pShdr+is)->sh_size);
			prmdi(otl);
				file.Seek((pShdr+is)->sh_offset, CFile::begin);	
		lt=(pShdr+is)->sh_size;
		adrs=(pShdr+is)->sh_addr;
				for(kolp=1;lt!=0;kolp++)
		{
		if(lt>512) { len=512; lt=lt-512;}
		else { len=lt; lt=0;}
		a=file.Read(bufch,len);
		if(a<len)
		{
		out1.Format("# Ошибка в задании размеров секций ;%s",str1);
		prmdier(out1);lrom[i].rom=0; 
		file.Close(); return(1);
		}
		
		b=WBufCom(adrs,len,bufch);
			if(b)
			{
			file.Close(); lrom[i].rom=0; return(1);
	
			}
		adrs=adrs+len;
		}
			continue;
			}
///////////////////////////////////////////////////////////////

			if((str1==".bss")||(str1==".sbss"))
			{
						for(int j=0;j<512;j++) bufch[j]=0;
			if((pShdr+is)->sh_size==0) continue;
			otl.Format("# секция %s: %X-%X: %d байт",str1,
				(pShdr+is)->sh_addr,(pShdr+is)->sh_addr+(pShdr+is)->sh_size,
				(pShdr+is)->sh_size);
			prmdi(otl);
			lrom[i].fbss=(pShdr+is)->sh_addr;
			lrom[i].end=lrom[i].fbss+(pShdr+is)->sh_size;
			lt=lrom[i].end-lrom[i].fbss;	
			adrs=lrom[i].fbss;
			for(kolp=1;lt!=0;kolp++)
				{
			
				if(lt>512) { len=512; lt=lt-512;}
					else { len=lt; lt=0;}
		
				b=WBufCom(adrs,len,bufch);
				if(b)
				{
					file.Close();lrom[i].rom=0; 
					return(1);
				}
				adrs+=len;
				}
			}
///////////////////////////////////////////
///////////////////////////////////////////
			if(str1==".stab")
			{
		
			lrom[i].pstab=(Elf32_stab*)malloc((pShdr+is)->sh_size);
			if(lrom[i].pstab==NULL)
			{
				prmdier("# Не хватает памяти РС для загрузки отладочной информации");
				prmdier("# если есть загруженные приложения, закройте их ");
				lrom[i].rom=0;file.Close();return(1);
			}
			file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			file.Read((UCHAR*)lrom[i].pstab,(pShdr+is)->sh_size);
			lrom[i].lstab=(pShdr+is)->sh_size;
			continue;
			}

			if(str1==".stabstr")
			{
		
			lrom[i].pstabst=(UCHAR*)malloc((pShdr+is)->sh_size);
			if(lrom[i].pstabst==NULL)
			{
				prmdier("# Не хватает памяти РС для загрузки отладочной информации");
				prmdier("# если есть загруженные приложения, закройте их ");
				lrom[i].rom=0;file.Close();return(1);
			}
			file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			file.Read((UCHAR*)lrom[i].pstabst,(pShdr+is)->sh_size);
			lrom[i].lstabst=(pShdr+is)->sh_size;
			continue;
			}

			if(str1==".symtab")
			{
		
			lrom[i].psym=(Elf32_External_Sym*)malloc((pShdr+is)->sh_size);
			if(lrom[i].psym==NULL)
			{
				prmdier("# Не хватает памяти РС для загрузки отладочной информации");
				prmdier("# если есть загруженные приложения, закройте их ");
				lrom[i].rom=0;file.Close();return(1);
			}
			file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			file.Read((UCHAR*)lrom[i].psym,(pShdr+is)->sh_size);
			lrom[i].lsym=(pShdr+is)->sh_size;
			continue;
			}

			if(str1==".strtab")
			{
		
			lrom[i].pstrtab=(UCHAR*)malloc((pShdr+is)->sh_size);
			if(lrom[i].pstrtab==NULL)
			{
				prmdier("# Не хватает памяти РС для загрузки отладочной информации");
				prmdier("# если есть загруженные приложения, закройте их ");
				lrom[i].rom=0;file.Close();return(1);
			}
			file.Seek((pShdr+is)->sh_offset, CFile::begin);	
			file.Read((UCHAR*)lrom[i].pstrtab,(pShdr+is)->sh_size);
			lrom[i].lstrtab=(pShdr+is)->sh_size;
			continue;
			}
	 }
	free(pShdr);
	 return (0);
}


///////////////////////////////////////////////////////////////////////////
/// поиск прграммного адреса по номеру строки в тексте конкретной программы
/// входная строка <имя файла>:< номер строки>, возврaщает 0 в случае успеха
int NomToAdrRom(int ind, CString str, UINT& adr)
{
	CString str1,s, strf,otl,otlsym,sleft,sright,com_dir;
	USHORT nom, kolstr;
	int in,i,k, j,i1;
	Elf32_stab* t_pstab;
	UINT t_lstab, lsek;
	UCHAR* t_pstabst, *t_pend;
	UINT t_lstabst, start_adr;

	s=str; s.TrimLeft(); s.TrimRight(); s.MakeLower();
	for(;;)
	{
		i1=s.Find('\\'); if(i1==(-1)) break;
		s.SetAt(i1,'/');
	}
	Slesh(s);
	if(lrom[ind].pstab==0) return(1);	// нет отладочной информации
	in=s.ReverseFind(':');
	strf=s.Left(in);
	for(i=0;i<=in; i++) s.SetAt(i,' ');  s.TrimLeft();
	nom=(USHORT)fpere(s);
	t_pstab=lrom[ind].pstab;
	t_pstabst=lrom[ind].pstabst;
	t_lstab=lrom[ind].lstab;
	t_lstabst=lrom[ind].lstabst;
	t_pend=((UCHAR*)t_pstab)+t_lstab;
	///// цикл по подсекциям
	while((UCHAR*)t_pstab<t_pend)
	{
////////////////////
//if(t_pstab->n_strx)
//{ otlsym=(const unsigned  char*)(t_pstabst+((t_pstab)->n_strx));
//}
//else otlsym="";
//otl.Format("%08X %02X %05d %08X\t%s",
//t_pstab->n_strx,t_pstab->n_type,t_pstab->n_desc,t_pstab->n_value,otlsym);
//prmdi(otl);
/////////////////////
		start_adr=0;
	kolstr=t_pstab->n_desc;
	lsek=t_pstab->n_value;
	com_dir=(const unsigned  char*)(t_pstabst+((t_pstab+1)->n_strx));
	com_dir.MakeLower();
	for(;;)
	{
		i1=com_dir.Find('\\'); if(i1==(-1)) break;
		com_dir.SetAt(i1,'/');
	}
	i1=com_dir.GetLength();
	Slesh(com_dir);
	for(j=1; j<=kolstr;j++)
	{
////////////////////
//if((t_pstab+j)->n_strx)
//{ otlsym=(const unsigned  char*)(t_pstabst+((t_pstab+j)->n_strx));
//}
//else otlsym="";
//otl.Format("%08X %02X %05d %08X\t%s",
//(t_pstab+j)->n_strx,(t_pstab+j)->n_type,(t_pstab+j)->n_desc,(t_pstab+j)->n_value,otlsym);
//prmdi(otl);
/////////////////////

		/// поиск первого появления названия файла
		if((t_pstab+j)->n_type!=0x84) continue;
		if(start_adr>((t_pstab+j)->n_value)) continue;
 	s=(const unsigned  char*)(t_pstabst+((t_pstab+j)->n_strx));
	s.MakeLower();
	for(;;)
	{
		i1=s.Find('\\'); if(i1==(-1)) break;
		s.SetAt(i1,'/');
	}
	Slesh(s);
	for(;;)
	{
	in=s.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=s.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) s.SetAt(i1,' ');
		s.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); s=sright+s;
	}
	}
	in=s.Find(':'); if(in==(-1)) s=com_dir+s;
	if (s!=strf) continue;
		start_adr=(t_pstab+j)->n_value;
		if((((t_pstab+j)->n_value)==((t_pstab+j-1)->n_value)) &&
		(((t_pstab+j-1)->n_type)==0x44))
		{
			if((t_pstab+j-1)->n_desc==nom)
			{
				adr=((t_pstab+j-1)->n_value);
				return(0);
			}
		}
			/// далее по типам 0х44 до конца include
		for(k=j+1;k<=kolstr;k++)
		{

////////////////////
//if((t_pstab+k)->n_strx)
//{ otlsym=(const unsigned  char*)(t_pstabst+((t_pstab+k)->n_strx));
//}
//else otlsym="";
//otl.Format("%08X %02X %05d %08X\t%s",
//(t_pstab+k)->n_strx,(t_pstab+k)->n_type,(t_pstab+k)->n_desc,(t_pstab+k)->n_value,otlsym);
//prmdi(otl);
/////////////////////

			if(((t_pstab+k)->n_type!=0x84) && ((t_pstab+k)->n_type!=0x44))
				continue;
			if((t_pstab+k)->n_type==0x44)
			{
				if((t_pstab+k)->n_desc==nom)
				{
					adr=(t_pstab+k)->n_value;
					return(0);
				}
				start_adr=(t_pstab+k)->n_value;
				continue;
			}
			if((t_pstab+k)->n_value<=start_adr) continue;
			else break;
		}
		if(start_adr) return(1);
	}
		/// на новую подсекцию
	t_pstab+=(kolstr+1); t_pstabst +=lsek;
	}
	return(1);
}



/////////////////////////////////////////////////////////
/// определение адреса по номеру строки
int NomToAdr( CString str, UINT& adr)
{
	CString s,otl;
	int k,i,in,k1,k2,k3,k4;
	char ch;
	UINT a;

	s=str;
	in=s.ReverseFind(':');
	if(in==(-1)) return(1);
	ch=s.GetAt(in+1);
	if(isdigit(ch))
	{
	if(lrom[last_ind].rom)
		{
		k=NomToAdrRom(last_ind,s,a);
		if(!k) 
			{adr=a; return(0);}
	}
		for(i=0;lrom[i].rom!=0;i++)
	{
			if(i==last_ind) continue;
		k=NomToAdrRom(i,s,a);
		if(k) continue;
		adr=a; last_ind=i; 
		mul_ind[0]=i;return(0);
	}
	return(1);
	}
// не число
	else
	{
	if(lrom[last_ind].rom)
	{

		k1=FindInclude(last_ind,s,a);
		if((!k1) &&(a)) 
		{adr=a; mul_ind[0]=last_ind;///////////////////////////
 return(0);}
	if(k1==1)
		
		{

			k4=FindIncludeSym(last_ind,s);
			if(!k4)
			{

				k2=FindLocalSym(last_ind,s,a);
				if((!k2) &&(a)) 
				{adr=a;mul_ind[0]=last_ind; return(0);}
				if(!k2)
				{
					k3=AdrFromSymRom(last_ind,s,a);
					if(!k3)
					{
					adr=a;mul_ind[0]=last_ind;
	mul_tip[0]=2;					
					return(0);
					}
				}
			}

		}
				if(k1==2)
			{
				k2=FindLocalSym(last_ind,s,a);
			
				if((!k2) &&(a)) 
				{adr=a; mul_ind[0]=last_ind;return(0);}
				if((!k2)||(k1==2))
				{
					k3=AdrFromSymRom(last_ind,s,a);
					if(!k3)
					{
					adr=a; mul_ind[0]=last_ind;
	mul_tip[0]=2;					
					return(0);
					}
				}
				}

				
				}	
	for(i=0;lrom[i].rom!=0;i++)
	{
		if(i==last_ind) continue;

		k1=FindInclude(i,s,a);
		if((!k1) &&(a)) 
			{adr=a; last_ind=i;mul_ind[0]=last_ind;return(0);}
		
			if(k1==1)
		{

			k4=FindIncludeSym(i,s);
			if(!k4)
			{
				k2=FindLocalSym(i,s,a);
				if((!k2) &&(a)) 
					{adr=a; last_ind=i;mul_ind[0]=last_ind;return(0);}
				if(!k2)
					{
					k3=AdrFromSymRom(i,s,a);
						if(!k3)
						{
						adr=a; last_ind=i;mul_ind[0]=last_ind;
	mul_tip[0]=2;						
						return(0);
						}
					}
			}
		}
			if(k1==2)
	{
				k2=FindLocalSym(i,s,a);
				if((!k2) &&(a)) 
					{adr=a; last_ind=i;mul_ind[0]=last_ind;return(0);}
				if((!k2)||(k1==2))
					{
					k3=AdrFromSymRom(i,s,a);
						if(!k3)
						{
						adr=a; last_ind=i;mul_ind[0]=last_ind;
	mul_tip[0]=2;							
						return(0);
						}
					}
			}

	}

	}

	for(i=0;lrom[i].rom!=0;i++)
	{
					k3=AdrFromSymAbc(i,s,a);
						if(!k3)
						{
						adr=a; last_ind=i;mul_ind[0]=last_ind;
mul_tip[0]=1;							
						
						return(0);
						}
			
	}
	
	
	return(1);
}
/////////////////////////////////////////////////////////////////
// поиск символа в файле, ind-индекс, сначала находит include
// в нем ищет типы 0х20 (глобальная переменная),
// 0х24 ( функция ), 0х26 ( переменная сегмента data),
// 0х28 ( переменная сегмента bss )
// возвращает 0-все в норме
//			 1 - не найдено ничего
//			 2 - найден include
int FindInclude(int ind, CString str, UINT& adr)
{
	CString com_dir,str1,s,sym, strf,otl,sleft,sright;
	USHORT  kolstr;
	int in,i,k, j,i1, princl;
	Elf32_stab* t_pstab;
	UINT t_lstab, lsek;
	UCHAR* t_pstabst, *t_pend;
	UINT t_lstabst, start_adr;

	adr=0;princl=0;
	s=str; s.TrimLeft(); s.TrimRight();
	for(;;)
	{
		i1=s.Find('\\'); if(i1==(-1)) break;
		s.SetAt(i1,'/');
	}
	Slesh(s);
	if(lrom[ind].pstab==0) return(1);	// нет отладочной информации
	in=s.ReverseFind(':');
	strf=s.Left(in);  strf.MakeLower();
	for(i=0;i<=in; i++) s.SetAt(i,' ');
	s.TrimLeft(); sym=s;
	t_pstab=lrom[ind].pstab;
	t_pstabst=lrom[ind].pstabst;
	t_lstab=lrom[ind].lstab;
	t_lstabst=lrom[ind].lstabst;
	t_pend=((UCHAR*)t_pstab)+t_lstab;
	///// цикл по подсекциям
	while((UCHAR*)t_pstab<t_pend)
	{
		start_adr=0;
	kolstr=t_pstab->n_desc;
	lsek=t_pstab->n_value;
	com_dir=(const unsigned  char*)(t_pstabst+((t_pstab+1)->n_strx));
	com_dir.MakeLower();
	for(;;)
	{
		i1=com_dir.Find('\\'); if(i1==(-1)) break;
		com_dir.SetAt(i1,'/');
	}
	Slesh(com_dir);
	com_dir.MakeLower();
	
	for(j=1; j<=kolstr;j++)
	{

		/// поиск первого появления названия файла
		if((t_pstab+j)->n_type!=0x84) continue;
		if(start_adr>((t_pstab+j)->n_value)) continue;
 	s=(const unsigned  char*)(t_pstabst+((t_pstab+j)->n_strx));
	s.MakeLower();
	for(;;)
	{
		i1=s.Find('\\'); if(i1==(-1)) break;
		s.SetAt(i1,'/');
	}
	Slesh(s);
	for(;;)
	{
	in=s.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=s.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) s.SetAt(i1,' ');
		s.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); s=sright+s;
	}
	}
	in=s.Find(':'); if(in==(-1)) s=com_dir+s;
	if (s!=strf) continue;
	princl=2;
	start_adr=(t_pstab+j)->n_value;
			/// далее по типам  до конца include
		for(k=j+1;k<=kolstr;k++)
		{

			if(((t_pstab+k)->n_type!=0x84)
				&& ((t_pstab+k)->n_type!=0x20)
				&& ((t_pstab+k)->n_type!=0x24)
				&& ((t_pstab+k)->n_type!=0x26)
				&& ((t_pstab+k)->n_type!=0x28) )
				continue;
			if((t_pstab+k)->n_type!=0x84)
			{
 	s=(const unsigned  char*)(t_pstabst+((t_pstab+k)->n_strx));
	in=s.Find(':');
	if(in==(-1)) continue;
	str1=s.Left(in);
	if(str1==sym)
	{
		adr=(t_pstab+k)->n_value;
	if(adr==0) return(2);
	if (((t_pstab+k)->n_type==0x26)
   ||((t_pstab+k)->n_type==0x28) ) mul_tip[0]=2;
	else mul_tip[0]=1;

		return(0);
	}
				start_adr=(t_pstab+k)->n_value;
				continue;
			}
			if((t_pstab+k)->n_value<=start_adr) continue;
			else break;
		}
		if(adr) return(0);
	}
		/// на новую подсекцию
	t_pstab+=(kolstr+1); t_pstabst +=lsek;
	}
	if(princl) return(2);
	return(1);
}

////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
// поиск символа в psym
int AdrFromSymRom(int ind, CString str, UINT& adr)
{
	CString str1,s,sym, strf,otl,sl,st;
	int in,i,i1,priz4=0;
	Elf32_External_Sym* t_psym=0;
	UINT t_lsym;
	UCHAR* t_pstrtab=0, *t_pend=0;
 
	s=str; s.TrimLeft(); s.TrimRight();
	if(lrom[ind].psym==0) return(1);	// нет отладочной информации
	in=s.ReverseFind(':');
	sl=s.Left(in);
	sl.MakeUpper();
	for(;;)
	{
		i1=sl.Find('\\'); if(i1==(-1)) break;
		sl.SetAt(i1,'/');
	}
	Slesh(sl);
	i1=sl.Find('/');
	if(i1==(-1)) sl="";
	if(sl=="")
	{
	for(i=0;i<=in; i++) s.SetAt(i,' ');
	s.TrimLeft(); sym=s;
	t_psym=lrom[ind].psym;
	t_pstrtab=lrom[ind].pstrtab;
	t_lsym=lrom[ind].lsym;
	t_pend=((UCHAR*)t_psym)+t_lsym;

	for(i=0;((UCHAR*)(t_psym+i))<t_pend;i++)
	{
	if(/*(((t_psym+i)->st_info)!=0x11) && (((t_psym+i)->st_info)!=0x12)
		&&*/(((t_psym+i)->st_info)!=0x1)&&(((t_psym+i)->st_info)!=0x2))
	continue;
	s=(const unsigned  char*)(t_pstrtab+((t_psym+i)->st_name));
	in=s.Find(':');if(in!=(-1))  str1=s.Left(in);
	else str1=s;
	in=str1.Find('.');
	if(in!=(-1)) str1=str1.Left(in);
	if(str1!=sym) continue;
	adr=(t_psym+i)->st_value; return(0);
	}
	adr=0; return(1);
	}
	else
	{
	for(i=0;((UCHAR*)(t_psym+i))<t_pend;i++)
	{
	if(	(((t_psym+i)->st_info)!=0x1)&&(((t_psym+i)->st_info)!=0x2)&&(((t_psym+i)->st_info)!=0x4))
	continue;
	if(((t_psym+i)->st_info)==0x4)
	{
	st=(const unsigned  char*)(t_pstrtab+((t_psym+i)->st_name));	
	st.MakeUpper();
	for(;;)
	{
		i1=st.Find('\\'); if(i1==(-1)) break;
		st.SetAt(i1,'/');
	}
	Slesh(st);
	if(st==sl) priz4=1;else priz4=0;
	}
	if(priz4)
	{

	s=(const unsigned  char*)(t_pstrtab+((t_psym+i)->st_name));
	in=s.Find(':');if(in!=(-1))  str1=s.Left(in);
	else str1=s;
	in=str1.Find('.');
	if(in!=(-1)) str1=str1.Left(in);
	if(str1!=sym) continue;
	adr=(t_psym+i)->st_value; return(0);
	}
	}
	adr=0; return(1);


	}
}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//определение файла и строки по адресу ( останов по символу )
int LineFromAdr(UINT adr, CString &str)
{
	CString line;

		for(int i=0;lrom[i].rom!=0;i++)
	{
		if((adr<lrom[i].ftext) || (adr>lrom[i].etext)) continue;
	int	k=LineFromAdrRom(i,adr,line);
		if(k) return(1);
		str=line; return(0);
	}
		return(1);
}
//////////////////////////////////////////////////////////
int FindLocalSym(int ind, CString str, UINT& adr)
{
	CString sleft,sright,str1,s,sym, str_sh,strf,otl;
	int in,i,i1;
	Elf32_External_Sym* t_psym;
	UINT t_lsym;
	UCHAR* t_pstrtab, *t_pend;
 
	s=str; s.TrimLeft(); s.TrimRight();
	if(lrom[ind].psym==0) return(1);	// нет отладочной информации
	in=s.ReverseFind(':');
	strf=s.Left(in); strf.MakeLower();
	int pr3=0;	
	for(;;)
	{
		i1=strf.Find('\\'); if(i1==(-1)) break;
		strf.SetAt(i1,'/');
	}
	Slesh(strf);

	for(i=0;i<=in; i++) s.SetAt(i,' ');
	s.TrimLeft(); sym=s;
	in=strf.ReverseFind('/');
	if(in!=(-1))
	{
		str_sh=strf;
	for(i=0;i<=in; i++) str_sh.SetAt(i,' ');
	str_sh.TrimLeft(); 
	}
	t_psym=lrom[ind].psym;
	t_pstrtab=lrom[ind].pstrtab;
	t_lsym=lrom[ind].lsym;
	t_pend=((UCHAR*)t_psym)+t_lsym;
	adr=0;
	for(i=0;((UCHAR*)(t_psym+i))<t_pend;i++)
	{

		if(((t_psym+i)->st_info)!=0x04) 
	continue;
	s=(const unsigned  char*)(t_pstrtab+((t_psym+i)->st_name));
	s.MakeLower();
		for(;;)
	{
		i1=s.Find('\\'); if(i1==(-1)) break;
		s.SetAt(i1,'/');
	}
	Slesh(s);
	for(;;)
	{
	in=s.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=s.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) s.SetAt(i1,' ');
		s.TrimLeft();
 		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); s=sright+s;
	}
	}
	in=s.Find(':');
	if((strf!=s)&&(str_sh!=s)) continue;
	/// далее ищем тип =1
	i++; pr3=1;
	for(;((UCHAR*)(t_psym+i))<t_pend;i++)
		{
				if(((t_psym+i)->st_info)!=0x01)
				{
					 break;
				}
		s=(const unsigned  char*)(t_pstrtab+((t_psym+i)->st_name));
		if(s==sym) 
		{
		adr=(t_psym+i)->st_value; return(0);
		}
		}
	}
	adr=0;
	if(pr3) return(0);return(1);
}
////////////////////////////////////////////////////////////////
// поиск #iclude в psym
int FindIncludeSym(int ind, CString str)
{
	CString sleft, sright,str_sh,str1,s,sym, strf,otl;
	int in,i,i1;
	Elf32_External_Sym* t_psym;
	UINT t_lsym;
	UCHAR* t_pstrtab, *t_pend;
 
	s=str; s.TrimLeft(); s.TrimRight();
	if(lrom[ind].psym==0) return(1);	// нет отладочной информации
	in=s.ReverseFind(':');if(in==(-1)) return(1);
	sym=s.Left(in); sym.MakeLower();
		for(;;)
	{
		i1=sym.Find('\\'); if(i1==(-1)) break;
		sym.SetAt(i1,'/');
	}
	Slesh(sym);
	for(;;)
	{
	in=sym.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=sym.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) sym.SetAt(i1,' ');
		sym.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); sym=sright+sym;
	}
	}
	in=sym.ReverseFind('/');
	if(in!=(-1))
	{
		str_sh=sym;
	for(i=0;i<=in; i++) str_sh.SetAt(i,' ');
	str_sh.TrimLeft(); 
	}
	t_psym=lrom[ind].psym;
	t_pstrtab=lrom[ind].pstrtab;
	t_lsym=lrom[ind].lsym;
	t_pend=((UCHAR*)t_psym)+t_lsym;

	for(i=0;((UCHAR*)(t_psym+i))<t_pend;i++)
	{
	if((((t_psym+i)->st_info)!=0x4)&&(((t_psym+i)->st_info)!=0x6))
	continue;
	s=(const unsigned  char*)(t_pstrtab+((t_psym+i)->st_name));

			for(;;)
	{
		i1=s.Find('\\'); if(i1==(-1)) break;
		s.SetAt(i1,'/');
	}
	Slesh(s);
	for(;;)
	{
	in=s.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=s.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) s.SetAt(i1,' ');
		s.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); s=sright+s;
	}
	}
	s.MakeLower();
	if((s==sym) ||(s==str_sh))	 return(0);
	}
	 return(1);
}
////////////////////////////////////////////////////////////////
// поиск символа с абс. адресом в psym
int AdrFromSymAbc(int ind, CString str, UINT& adr)
{
	CString str1,s,sym, strf,otl;
	int in,i;
	Elf32_External_Sym* t_psym;
	UINT t_lsym;
	UCHAR* t_pstrtab, *t_pend;
 
	s=str; s.TrimLeft(); s.TrimRight();
	if(lrom[ind].psym==0) return(1);	// нет отладочной информации
	in=s.ReverseFind(':');
	for(i=0;i<=in; i++) s.SetAt(i,' ');
	s.TrimLeft(); sym=s;
	t_psym=lrom[ind].psym;
	t_pstrtab=lrom[ind].pstrtab;
	t_lsym=lrom[ind].lsym;
	t_pend=((UCHAR*)t_psym)+t_lsym;

	for(i=0;((UCHAR*)(t_psym+i))<t_pend;i++)
	{
	if((((t_psym+i)->st_info)!=0x11) && (((t_psym+i)->st_info)!=0x12))
	continue;
	s=(const unsigned  char*)(t_pstrtab+((t_psym+i)->st_name));
	in=s.Find(':');if(in!=(-1))  str1=s.Left(in);
	else str1=s;
	if(str1!=sym) continue;
	adr=(t_psym+i)->st_value; return(0);
	}
	adr=0; return(1);
}
//////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/// поиск функции в тексте конкретной программы по адресу
/// выходная строка <имя файла>,
// <указатель на тип=0х24>,<указатель на начало сегмента stabstr>
// <кол-во структур до конца сегмента stab>, возврaщает 0 в случае успеха
int FunFromAdrRom(int ind, UINT adr,CString& str,int &ost,
				 Elf32_stab* &pstab,UCHAR* &pstabs )
{
	CString sleft,sright,str1,s, strf,otl,com_dir;
	USHORT nom=0, kolstr;
	int in, k,i1,i2 ,j;
	Elf32_stab* t_pstab;
	UINT t_lstab, lsek;
	UCHAR* t_pstabst, *t_pend;
	UINT t_lstabst, start_adr;

	if(lrom[ind].pstab==0) return(1);	// нет отладочной информации
	t_pstab=lrom[ind].pstab;
	t_pstabst=lrom[ind].pstabst;
	t_lstab=lrom[ind].lstab;
	t_lstabst=lrom[ind].lstabst;
	t_pend=((UCHAR*)t_pstab)+t_lstab;
	///// цикл по подсекциям
		start_adr=0;
	while((UCHAR*)t_pstab<t_pend)
	{
		start_adr=0;
	kolstr=t_pstab->n_desc;	// количество структур в секции
	lsek=t_pstab->n_value;
		com_dir=(const unsigned  char*)(t_pstabst+((t_pstab+1)->n_strx));
	com_dir.MakeLower();
	for(;;)
	{
		i1=com_dir.Find('\\'); if(i1==(-1)) break;
		com_dir.SetAt(i1,'/');
	}
	Slesh(com_dir);
	for(j=1; j<=kolstr;j++)
	{

		/// поиск первого появления названия файла
		if((t_pstab+j)->n_type!=0x84) continue;
 	str=(const unsigned  char*)(t_pstabst+((t_pstab+j)->n_strx));
	for(;;)
	{
		i1=str.Find('\\'); if(i1==(-1)) break;
		str.SetAt(i1,'/');
	}
	Slesh(str);
	
	for(;;)
	{
	in=str.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=str.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) str.SetAt(i1,' ');
		str.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); str=sright+str;
	}
	}
	in=str.Find(':'); if(in==(-1)) str=com_dir+str;
	if(start_adr>((t_pstab+j)->n_value)) continue;
		start_adr=(t_pstab+j)->n_value;
	if(adr<start_adr) return(1);
		if((((t_pstab+j)->n_value)==((t_pstab+j-1)->n_value)) &&
		(((t_pstab+j-1)->n_type)==0x44))
		{
			if(adr==start_adr)
			{
				for(;;)
				{
					i1=str.Find('/'); if(i1==(-1)) break;
					str.SetAt(i1,'\\');
				}
				for(i2=j;i2<=kolstr;i2++)
				{
					if(((t_pstab+i2)->n_type)!=0x24) continue;
					ost=kolstr-i2; pstab=t_pstab+i2;
					pstabs=t_pstabst;

				return(0);
				}
				return(1);
			}
		}
			/// далее по типам 0х44 до конца include
		for(k=j+1;k<=kolstr;k++)
		{

			if(((t_pstab+k)->n_type!=0x84) && ((t_pstab+k)->n_type!=0x44))
				continue;

	//////////////////////////////////////////////////////////////////////////
			if((t_pstab+k)->n_type==0x84)
			{

			str=(const unsigned  char*)(t_pstabst+((t_pstab+k)->n_strx));
	for(;;)
	{
		i1=str.Find('\\'); if(i1==(-1)) break;
		str.SetAt(i1,'/');
	}
	Slesh(str);
	for(;;)
	{
	in=str.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=str.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) str.SetAt(i1,' ');
		str.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); str=sright+str;
	}
	}
	in=str.Find(':'); if(in==(-1)) str=com_dir+str;
			}

			//////////////////////////////////////////////////////////////////////////
			//////////////////////////////////////////////////////////////////////////
					
			
			
			if((t_pstab+k)->n_type==0x44)
			{
			if(adr==(t_pstab+k)->n_value)
			{
			
				str1.Format("%d",(t_pstab+k)->n_desc);// str=str+":"+str1;
				for(;;)
				{
					i1=str.Find('/'); if(i1==(-1)) break;
					str.SetAt(i1,'\\');
				}
				for(i2=k;i2<=kolstr;i2++)
				{
					if(((t_pstab+i2)->n_type)!=0x24) continue;
					ost=kolstr-i2; pstab=t_pstab+i2;
					pstabs=t_pstabst;

				return(0);
				}
				
				return(1);
			}
			if((adr)<((t_pstab+k)->n_value))
			{
			
				str1.Format("%d",nom); 
				for(;;)
				{
					i1=str.Find('/'); if(i1==(-1)) break;
					str.SetAt(i1,'\\');
				}
				for(i2=k;i2<=kolstr;i2++)
				{
					if(((t_pstab+i2)->n_type)!=0x24) continue;
					ost=kolstr-i2; pstab=t_pstab+i2;
					pstabs=t_pstabst;

				return(0);
				}
				return(1);
			}
				start_adr=(t_pstab+k)->n_value;
				continue;
			}
		}
	}
		/// на новую подсекцию
	t_pstab+=(kolstr+1); t_pstabst +=lsek;
	}
	return(1);
}


//////////////////////////////////////////////////////////////////////////
//// вывод локальных переменных в Results.txt
int LocalsInResult(UINT adr)
{
	CString nam_per, nam_reg,strt,line,str,pr,str_pr,name_type;
	int ost,in,flo=0,value;
	Elf32_stab* pstab;
	UCHAR* pstabs,*ptc,type,ch,cht;
	UINT dat,adrt,ft, fp,strx;
	USHORT adrs,adrf,desc;
	union {
		UINT hl[2];
		double dou;
		}fd;
	union {
		UINT dat;
		float datf;
		}fd1;
	double datd;

	for(int i=0;lrom[i].rom!=0;i++)
	{
		if((adr<lrom[i].ftext) || (adr>lrom[i].etext)) continue;
	if(lrom[i].pstab==0) return(1);	// нет отладочной информации

	int	k=FunFromAdrRom(i,  adr, str, ost,
				  pstab, pstabs );

		if(k) return(1);


		pr="# файл "+str; prmdi(pr);
	adrf=(pstab-1)->n_desc;adrs=(pstab)->n_desc;
		ptc=pstabs+(pstab)->n_strx;
	strt=(const unsigned  char*)ptc;
		in=strt.Find(':'); if(in==(-1))
		{
			prmdier("# ошибка при выборе имени функции");
				return(1);
		}
		pr=strt.Left(in); 
		strt="# функция  "+pr;
		prmdi(strt);
	UINT adr_addiu=(pstab)->n_value;
	fp=ReadWord(adr_addiu);
	short int offset_add1=(short int)(fp&0xFFFF);
	int offset_addiu=(int) offset_add1;
		// read $fp
	CString lo;

	int i1;
	for(i1=0;i1<38;i1++)
	{
		lo=name_regs[i1];
		lo.MakeLower();
		if("$sp"==lo)	//name_regs[i])
			break;
	}
	if(i1!=38)
	{
		adrt=(i1*4)+adr_mail+adr_regs;
		fp=ReadWord(adrt);
	}
	///////////////////////////////////////////

		for(int j=1;j<=ost;j++)
		{
			type=	(pstab+j)->n_type;
			desc=(pstab+j)->n_desc;
			strx=(pstab+j)->n_strx;
			int offset_alf=(int)((pstab+j)->n_value);
			value=offset_alf-offset_addiu;

			if((type==0x44)||(type==0x84)||(type==0x00)) return(0);
		if(type==0x40)
		{
		nam_per=(const unsigned  char*)(pstabs+strx);
			in=nam_per.Find(':');if(in==(-1)) return(1);
					value=((pstab+j)->n_value);;

			if(value>37)
			
			flo=1; else flo=0;name_type=nam_per;
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			nam_per=nam_per.Left(in);
				 cht=name_type.GetAt(0);
				 if(isdigit(cht))
				 {
					 cht='t'; name_type="t"+name_type;
				 }
				name_type.SetAt(0,' '); name_type.TrimLeft();

			str_pr="# "+nam_per+"\t";
			if(flo)
			{
				nam_reg.Format("%s",name_fregs[value-38]);
				str_pr+="("+nam_reg+")"+"\t";
			}
			else
			{
				nam_reg=name_regs_st[value-1];
				str_pr+="("+nam_reg;
			ch=nam_reg.GetAt(1);
				if(isdigit(ch))
				{
					nam_reg=name_regs[value-1];
					str_pr+=","+nam_reg+")\t";
				}
				else
				{
					str_pr+=")\t";
				}
			}
			// read register
				if(flo)
				{
			if((cht=='p')||(cht=='r')||(cht=='t'))
			{
		
				 ft=fpere(name_type);
				if (ft==12)
				{
				adrt=(value-38)*4+adr_fregs+adr_mail;
					fd1.dat=ReadWord(adrt);
			datd=(double )fd1.datf;
					nam_reg.Format("= %e",datd);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
				if ((ft==13)||(ft==14))
				{
				adrt=(value-38)*4+adr_fregs+adr_mail;
					fd.hl[0]=ReadWord(adrt);
				adrt=(value-37)*4+adr_fregs+adr_mail;
					fd.hl[1]=ReadWord(adrt);
					nam_reg.Format("= %.18g",fd.dou);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}

			}

					adrt=(value-38)*4+adr_fregs+adr_mail;

					dat=ReadWord(adrt);
					nam_reg.Format("= 0x%08X",dat);
					str_pr+=nam_reg; prmdi(str_pr);continue;
				}
				else
				{

					adrt=(value-1)*4+adr_regs+adr_mail;

					dat=ReadWord(adrt);
					nam_reg.Format("= 0x%08X",dat);
					str_pr+=nam_reg; prmdi(str_pr);continue;
				}
			}
/////////////////////////////////////////////////////////////
		if(type==0xa0)
		{
			adrt=fp+value;
			nam_per=(const unsigned  char*)(pstabs+strx);
			name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			nam_per=nam_per.Left(in);
			 cht=name_type.GetAt(0);
				 if(isdigit(cht))
				 {
					 cht='t'; name_type="t"+name_type;
				 }
				name_type.SetAt(0,' '); name_type.TrimLeft();

			str_pr="# "+nam_per+"\t"+"(<$sp>+";
			dat=ReadWord(adrt);
					fd1.dat=ReadWord(adrt);
			datd=(double )fd1.datf;
			strt.Format("0x%X",value);
			str_pr+=strt+")\t= ";
			if((cht=='p')||(cht=='r')||(cht=='t'))
			{
		
				 ft=fpere(name_type);
				if (ft==12)
				{
					nam_reg.Format("= %e",datd);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
				if ((ft==13)||(ft==14))
				{
					fd.hl[0]=dat;
					fd.hl[1]=ReadWord(adrt+4);
					nam_reg.Format("= %.18g",fd.dou);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
			
			}			
			strt.Format("0x%08X",dat);
			str_pr+=strt;
			prmdi(str_pr);
			continue;
		}
		////////////////////////////////////////////////
		if(type==0x26)
		{
			if((desc>adrf)) return(0);
			adrt=((pstab+j)->n_value);;
			nam_per=(const unsigned  char*)(pstabs+strx);name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			nam_per=nam_per.Left(in);
			 cht=name_type.GetAt(0);
				 if(isdigit(cht))
				 {
					 cht='t'; name_type="t"+name_type;
				 }
				name_type.SetAt(0,' '); name_type.TrimLeft();

			str_pr="# "+nam_per+"\t";
			dat=ReadWord(adrt);
					fd1.dat=ReadWord(adrt);
			datd=(double )fd1.datf;
			strt.Format("0x%08X",adrt); str_pr+="(*"+strt+")"+"\t= ";
			strt.Format("0x%X",value);
			if((cht=='p')||(cht=='r')||(cht=='t'))
			{
		
				 ft=fpere(name_type);
				if (ft==12)
				{
					nam_reg.Format("= %e",datd);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
				if ((ft==13)||(ft==14))
				{
					fd.hl[0]=dat;
					fd.hl[1]=ReadWord(adrt+4);
					nam_reg.Format("= %.18g",fd.dou);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
			
			}			
			
			strt.Format("0x%08X",dat);
			str_pr+=strt;
			prmdi(str_pr);
			continue;
		}
		////////////////////////////////////////////////
		if(type==0x28)
		{
			if((desc>adrf)) return(0);
			adrt=((pstab+j)->n_value);;
			nam_per=(const unsigned  char*)(pstabs+strx);
			name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			nam_per=nam_per.Left(in);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			nam_per=nam_per.Left(in);
			 cht=name_type.GetAt(0);
				 if(isdigit(cht))
				 {
					 cht='t'; name_type="t"+name_type;
				 }
				name_type.SetAt(0,' '); name_type.TrimLeft();

			str_pr="# "+nam_per+"\t";
			dat=ReadWord(adrt);
								fd1.dat=dat;
			datd=(double )fd1.datf;
			strt.Format("0x%08X",adrt); str_pr+="(*"+strt+")"+"\t= ";
			strt.Format("0x%X",value);
			if((cht=='p')||(cht=='r')||(cht=='t'))
			{
		
				 ft=fpere(name_type);
				if (ft==12)
				{
				nam_reg.Format("= %e",datd);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
				if ((ft==13)||(ft==14))
				{
					fd.hl[0]=dat;
					fd.hl[1]=ReadWord(adrt+4);
					nam_reg.Format("= %.18g",fd.dou);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
			
			}			
			
			strt.Format("0x%08X",dat);
			str_pr+=strt;
			prmdi(str_pr);
			continue;
		}
		////////////////////////////////////////////////
/////
		if(type==0x80)
		{
			if((desc>adrf)) return(0);
			adrt=fp+value;
			nam_per=(const unsigned  char*)(pstabs+strx);
			name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			nam_per=nam_per.Left(in);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			 cht=name_type.GetAt(0);
				 if(isdigit(cht))
				 {
					 cht='t'; name_type="t"+name_type;
				 }
				name_type.SetAt(0,' '); name_type.TrimLeft();


			str_pr="# "+nam_per+"\t(<sp>+";
			strt.Format("0x%X",value);str_pr+=strt+")\t= ";
			dat=ReadWord(adrt);fd1.dat=dat; datd=(double)fd1.datf;
			if((cht=='p')||(cht=='r')||(cht=='t'))
			{
		
				 ft=fpere(name_type);
				if (ft==12)
				{
					nam_reg.Format("= %e",datd);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
				if ((ft==13)||(ft==14))
				{
					fd.hl[0]=dat;
					fd.hl[1]=ReadWord(adrt+4);
					nam_reg.Format("= %.18g",fd.dou);
					str_pr+=nam_reg;prmdi(str_pr);
					continue;
				}
			
			}			
			strt.Format("0x%08X",dat);
			str_pr+=strt;
			prmdi(str_pr);
			continue;
		}
		///////////////////////////////////////////
		}
		return(0);
	}
		return(1);
}

//////////////////////////////////////////////////////////////////////////
// определение диапазона адресов строки по адресу 
int OnFindDiap(UINT adr,UINT &adr_ns,UINT& adr_ks)
{
	CString line;
	
	adr_ks=0xFFFFFFFF;
		for(int i=0;lrom[i].rom!=0;i++)
	{
		if((adr<lrom[i].ftext) || (adr>lrom[i].etext)) continue;
	int	k=DiapFromAdrRom(i,adr,adr_ns,adr_ks);
		if(k) return(1);
		 return(0);
	}
		return(1);
}
//////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/// поиск диапазона адресов строки в  конкретной программе по адресу в строке
///  возврaщает 0 в случае успеха
int DiapFromAdrRom(int ind, UINT adr,UINT& adr_n,UINT& adr_k)
{
	CString sleft,sright,str1,s, strf,otl,com_dir;
	USHORT  kolstr;
	int  k;
	Elf32_stab* t_pstab;
	UINT t_lstab, lsek;
	UCHAR* t_pstabst, *t_pend;
	UINT t_lstabst;

	if(lrom[ind].pstab==0) return(1);	// нет отладочной информации
	adr_n=0;
	t_pstab=lrom[ind].pstab;
	t_pstabst=lrom[ind].pstabst;
	t_lstab=lrom[ind].lstab;
	t_lstabst=lrom[ind].lstabst;
	t_pend=((UCHAR*)t_pstab)+t_lstab;
	///// цикл по подсекциям
	while((UCHAR*)t_pstab<t_pend)
	{
	kolstr=t_pstab->n_desc;	// количество структур в секции
	lsek=t_pstab->n_value;
	
	for(k=1; k<=kolstr;k++)
		{

			/// далее по типам 0х44 до конца include

			if((t_pstab+k)->n_type!=0x44)
				continue;

			if((adr>=(t_pstab+k)->n_value)&&(adr_n<(t_pstab+k)->n_value))
			adr_n=(t_pstab+k)->n_value;

			if(adr<(t_pstab+k)->n_value)
			{
				adr_k=(t_pstab+k)->n_value;
			return(0);
			}


		}
		/// на новую подсекцию
	t_pstab+=(kolstr+1); t_pstabst +=lsek;
	}

	if(!adr_n)
	return(1);
	else return(0);
}


//////////////////////////////////////////////////////////////////////////
void Slesh(CString &str)
{
	CString s,sl;
	s=str;
	for(;;)
	{
	int in=s.Find("//");
	if(in==(-1))
	{
		str=s;
		return;
	}
	sl=s.Left(in+1);
	for(int i=0;i<=in+1;i++) s.SetAt(i,' ');
	s.TrimLeft(); s=sl+s;

	}
}
////////////////////////////////////////////
CString No_Met[]={
	"__gnu_compiled_c",
		"gcc2_compiled.",
		"_ftext",
		"_etext",
		""
};
////////////////////////////////////////////////////////////////
// поиск символа в psym по адресу
int MetFromAdrRom(int ind, CString &str, UINT adr)
{
	CString str1,sl,s,sym, strf,otl;
	int in,i,j;
	Elf32_External_Sym* t_psym;
	UINT t_lsym;
	UCHAR* t_pstrtab, *t_pend;
 
	str=""; 

	if(lrom[ind].psym==0) return(1);	// нет отладочной информации
	t_psym=lrom[ind].psym;
	t_pstrtab=lrom[ind].pstrtab;
	t_lsym=lrom[ind].lsym;
	t_pend=((UCHAR*)t_psym)+t_lsym;

	for(i=0;((UCHAR*)(t_psym+i))<t_pend;i++)
	{
	if((((t_psym+i)->st_info)!=0x11) && (((t_psym+i)->st_info)!=0x12)
		&&(((t_psym+i)->st_info)!=0x1))
	continue;
	if(adr!=((t_psym+i)->st_value)) continue;
	s=(const unsigned  char*)(t_pstrtab+((t_psym+i)->st_name));
	in=s.Find(':');if(in!=(-1))  str1=s.Left(in);
	else str1=s; 
	for(j=0;No_Met[j]!="";j++)
	{
		if(No_Met[j]==str1) break;
	}
	if(No_Met[j]==str1) continue;
	
	str=str1; return(0);
	}
	 return(1);
}
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//определение метки по адресу ( останов по символу )
int MetFromAdr(UINT adr, CString &str)
{
	CString line;
	str="";
		for(int i=0;lrom[i].rom!=0;i++)
	{
		if((adr<lrom[i].ftext) || (adr>lrom[i].etext)) continue;
	int	k=MetFromAdrRom(i, str,  adr);
		if(k) return(1);
		 return(0);
	}
		return(1);
}
//////////////////////////////////////////////////////////
#define WM_MDI30                   WM_APP+30
UINT adr_vib;
CString met_vib;
UINT multi_adr[200];
CString multi_met[200];
UINT mul_ind[200];
UINT mul_tip[200];	//=1 global, =2 static
int multi_ind;
//////////////////////////////////////////////////////////
//определение адресов идентификаторов при отсутствии пути к исходнику
// im - входное имя
// adr - сюда запишется адрес
// e_im - сюда запишется имя программы и идентификатор - <ghja.e:met1>
//
int AdrFromIdent(CString im, UINT &adr,CString& e_im)
{

	UINT a;
	int i;
	CString prog, met,imful,otl;

	imful=im; imful.TrimLeft(); imful.TrimRight();
		if(imful=="")
		
		 return(1);
		
	for(;;)
	{
		char ch=imful.GetAt(0);
		if((ch=='$') ||(ch=='%')||(ch=='^')||(ch=='&')||(ch=='*')
			||(ch=='(') ||(ch==')') ||(ch=='-') ||(ch=='=')
			||(isdigit(ch))|| (ch==' ')
			||(ch=='+') ||(ch=='|')||(ch=='\\') ||(ch=='[')
			||(ch==']') ||(ch=='{')||(ch=='}') ||(ch==';')
			||(ch=='"') ||(ch==':')||(ch=='\'') ||(ch==',')
			||(ch=='.') ||(ch=='/')||(ch=='<') ||(ch=='>')||(ch=='~'))
		{
			imful.SetAt(0,' '); imful.TrimLeft();if(imful=="") return(1);
			continue;
		}
		break;
	}
	for(;;)
	{
		if(imful=="")	 return(1);
		
		int dd=imful.GetLength(); dd--;
		char ch=imful.GetAt(dd);
		if((ch=='$') ||(ch=='%')||(ch=='^')||(ch=='&')||(ch=='*')
			||(ch=='(') ||(ch==')') ||(ch=='-') ||(ch=='=')
			||(ch=='+') ||(ch=='|')||(ch=='\\') ||(ch=='[')
			||(ch==']') ||(ch=='{')||(ch=='}') ||(ch==';')||(ch==' ')
			||(ch=='"') ||(ch==':')||(ch=='\'') ||(ch==',')
			||(ch=='.') ||(ch=='/')||(ch=='<') ||(ch=='>')||(ch=='~'))
		{
			imful.SetAt(dd,' '); imful.TrimRight();if(imful=="") return(1);
			continue;
		}
		break;
	}

	multi_met[0]=""; multi_ind=0;
	int in=imful.Find(":");
	if(in==(-1))
	{
		prog=""; met=imful;
	}
	else
	{
		prog=imful.Left(in);
		for(i=0;i<=in;i++)
		{
			imful.SetAt(i,' ');
		}
		imful.TrimLeft();
		met=imful;
	}

	//// поиск в *.e
	CString right,part;
	int k,in1,lprog;

		for(i=0;lrom[i].rom!=0;i++)
	{
				if(lrom[i].psym==0) continue;	// нет отладочной информации
				right=*lrom[i].rom;

				if(prog!="")
			{
				lprog=prog.GetLength();
				right=*lrom[i].rom;
				right=right.Right(lprog);
				right.MakeLower();prog.MakeLower();
			if(right!=prog) continue;
			}
			int		k3=AdrFromSymRom(i,met,a);
			if(k3) continue;
			if(!k3)
			{
						if(multi_ind)
						{
							k=multi_ind;
						if(k==multi_ind)	//не нашли
					{
						multi_adr[multi_ind]=a;
						mul_ind[multi_ind]=i;
						in=right.ReverseFind('\\');
						in1=right.ReverseFind('/');
						if(in==(-1)) in=in1;
							else {
								if((in1!=(-1))&&(in!=(-1))) 
							{
							if(in<=in1) in=in1;
							}
							}
					int inl=right.GetLength();right=right.Right(inl-in-1);
					multi_met[multi_ind]=right+':'+met;
	mul_tip[multi_ind]=2;
					multi_ind++;
						continue;
						}
						}
				
						
					///////первый раз	
					if(!multi_ind)
					{
					multi_adr[multi_ind]=a; last_ind=i;
						mul_ind[multi_ind]=i;
						in=right.ReverseFind('\\');
						in1=right.ReverseFind('/');
						if(in==(-1)) in=in1;
						else
						{
							if((in1!=(-1))&&(in!=(-1))) 
							{
							if(in<=in1) in=in1;
							}
						}
					int inl=right.GetLength();right=right.Right(inl-in-1);
					multi_met[multi_ind]=right+':'+met;
	mul_tip[multi_ind]=2;
					multi_ind++;
						continue;
					}
				}
		}


		for(i=0;lrom[i].rom!=0;i++)
	{
				right=*lrom[i].rom;
				if(lrom[i].psym==0) break;	// нет отладочной информации

			if(prog!="")
			{
				lprog=prog.GetLength();
				right=*lrom[i].rom;
				right=right.Right(lprog);
				right.MakeLower();prog.MakeLower();
			if(right!=prog) continue;

				
			}
				int	k3=AdrFromSymAbc(i,met,a);
			if(k3) continue;
			if(!k3)
			{
						if(multi_ind)
						{
							k=multi_ind;
						if(k==multi_ind)	//не нашли
					{
						multi_adr[multi_ind]=a;
						mul_ind[multi_ind]=i;	// это индекс в lrom
						in=right.ReverseFind('\\');
						in1=right.ReverseFind('/');
						if(in==(-1)) in=in1;
							else {
								if((in1!=(-1))&&(in!=(-1))) 
							{
							if(in<=in1) in=in1;
							}
							}
					int inl=right.GetLength();right=right.Right(inl-in-1);
					multi_met[multi_ind]=right+':'+met;
	mul_tip[multi_ind]=1;
					multi_ind++;
						continue;
						}
						}
					///////первый раз	
					if(!multi_ind)
					{
					multi_adr[multi_ind]=a; last_ind=i;
						mul_ind[multi_ind]=i;
						in=right.ReverseFind('\\');
						in1=right.ReverseFind('/');
						if(in==(-1)) in=in1;
						else
						{
							if((in1!=(-1))&&(in!=(-1))) 
							{
							if(in<=in1) in=in1;
							}
						}
					int inl=right.GetLength();right=right.Right(inl-in-1);
					multi_met[multi_ind]=right+':'+met;
	mul_tip[multi_ind]=1;
					multi_ind++;
						continue;
					}
				}
		}
	if(!multi_ind)
	{ e_im="";		return(1);}
		if(multi_ind==1)
		{adr=multi_adr[0]; 
		e_im=multi_met[0]; return(0);}
	SendMessage(m_W,WM_MDI30,0,0);
			if(met_vib=="")
			{e_im="";return(1);}
			else 
			{
				adr=adr_vib; e_im=met_vib;return(0);
			}
}	
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/// поиск строки в тексте конкретной программы по адресу
/// выходная строка <имя файла>:< номер строки>, возврaщает 0 в случае успеха
int LineFromAdrRom(int ind, UINT adr,CString& str)
{
	CString com_dir_old="",file_old="", sleft,sright,str1,s, strf,otl,com_dir,str_old;
	USHORT nom, kolstr,nom1;
	int in, k,i1 ,j,prold;
	Elf32_stab* t_pstab;
	UINT t_lstab, lsek;
	UCHAR* t_pstabst, *t_pend;
	UINT t_lstabst, start_adr;
	if(lrom[ind].pstab==0) return(1);	// нет отладочной информации
	t_pstab=lrom[ind].pstab;
	t_pstabst=lrom[ind].pstabst;
	t_lstab=lrom[ind].lstab;
	t_lstabst=lrom[ind].lstabst;
	t_pend=((UCHAR*)t_pstab)+t_lstab;
	///// цикл по подсекциям
	nom1=0;
		start_adr=0;
	while((UCHAR*)t_pstab<t_pend)
	{
		start_adr=0;
	kolstr=t_pstab->n_desc;	// количество структур в секции
	lsek=t_pstab->n_value;
		com_dir=(const unsigned  char*)(t_pstabst+((t_pstab+1)->n_strx));
	com_dir.MakeLower();
	for(;;)
	{
		i1=com_dir.Find('\\'); if(i1==(-1)) break;
		com_dir.SetAt(i1,'/');
	}
	Slesh(com_dir);
	com_dir.MakeLower();
	for(j=1; j<=kolstr;j++)
	{

		/// поиск первого появления названия файла
		if((t_pstab+j)->n_type!=0x84) continue;
 	str=(const unsigned  char*)(t_pstabst+((t_pstab+j)->n_strx));
	for(;;)
	{
		i1=str.Find('\\'); if(i1==(-1)) break;
		str.SetAt(i1,'/');
	}
	Slesh(str);
	for(;;)
	{
	in=str.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=str.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) str.SetAt(i1,' ');
		str.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); str=sright+str;
	}
	}
	in=str.Find(':'); if(in==(-1)) str=com_dir+str;
	if(start_adr>((t_pstab+j)->n_value)) continue;
///////////////////
		if(file_old=="")
		{file_old=str;com_dir_old=com_dir;
		}
		if((file_old!="")&&(adr<((t_pstab+j)->n_value)))
		{
	{
		
/////
	for(;;)
	{
		i1=file_old.Find('\\'); if(i1==(-1)) break;
		file_old.SetAt(i1,'/');
	}
	Slesh(file_old);
	for(;;)
	{
	in=file_old.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=file_old.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) file_old.SetAt(i1,' ');
		file_old.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); file_old=sright+file_old;
	}
	}
	in=file_old.Find(':'); if(in==(-1)) file_old=com_dir_old+file_old;

			str1.Format("%d",nom1); str=file_old+":"+str1;
				for(;;)
				{
					i1=str.Find('/'); if(i1==(-1)) break;
					str.SetAt(i1,'\\');
				}
	if(nom1==0) return(1);
				return(0);
	}
		}
	else
	{
		file_old=str;//continue;
	}
		start_adr=(t_pstab+j)->n_value;
	if((adr<start_adr)&&(nom1==0)) return(1);
		if((((t_pstab+j)->n_value)==((t_pstab+j-1)->n_value)) &&
		(((t_pstab+j-1)->n_type)==0x44))
		{
				nom=(t_pstab+j-1)->n_desc;
				if((j+1)<=kolstr)
				{
					for(;;)
					{
						if((((t_pstab+j+1)->n_type)==0x44)&&
							((((t_pstab+j+1)->n_value))==((t_pstab+j)->n_value)))
						{
							nom=(t_pstab+j+1)->n_desc;
							j++; continue;
						}
						else break;
					}
				}
			
			if(adr==start_adr)
			{


				str1.Format("%d",nom); str=str+":"+str1;
				for(;;)
				{
					i1=str.Find('/'); if(i1==(-1)) break;
					str.SetAt(i1,'\\');
				}


				return(0);
			}
		}
			/// далее по типам 0х44 до конца include
		for(k=j+1;k<=kolstr;k++)
		{

			if(((t_pstab+k)->n_type!=0x84) && ((t_pstab+k)->n_type!=0x44))
				continue;
			//////////////////////////////////////////////////////////////////////////

			if((t_pstab+k)->n_type==0x84)
			{

			str=(const unsigned  char*)(t_pstabst+((t_pstab+k)->n_strx));
	for(;;)
	{
		i1=str.Find('\\'); if(i1==(-1)) break;
		str.SetAt(i1,'/');
	}
	Slesh(str);
prold=0;
if(str!=file_old)
{
prold=1;str_old=file_old;file_old=str;
}
	for(;;)
	{
	in=str.Find("..");if(in==(-1)) break;
	if(in!=(-1))
	{
		sleft=str.Left(in-1);
		for(i1=0; i1<=(in+1);i1++) str.SetAt(i1,' ');
		str.TrimLeft();
		in=sleft.ReverseFind('/'); if(in==(-1) ) break;
		sright=sleft.Left(in); str=sright+str;
	}
	}
	in=str.Find(':'); if(in==(-1)) str=com_dir+str;
			}

			//////////////////////////////////////////////////////////////////////////
			//////////////////////////////////////////////////////////////////////////
			if(((t_pstab+k)->n_type==0x44) && 
				((t_pstab+k)->n_value<adr))
				nom1=(t_pstab+k)->n_desc;
			if((t_pstab+k)->n_type==0x44)
			{
			nom=(t_pstab+k)->n_desc;
				if((k+1)<=kolstr)
				{
					for(;;)
					{
						if((((t_pstab+k+1)->n_type)==0x44)&&
//						if(((((t_pstab+k+1)->n_type)==0x44)||((t_pstab+k+1)->n_type)==0x24))&&
							((((t_pstab+k)->n_value))==((t_pstab+k+1)->n_value)))
						{
							nom=(t_pstab+k+1)->n_desc;
							k++; continue;
						}
						else break;
					}
				}

			if(adr==((t_pstab+k)->n_value))
			{
				str1.Format("%d",(t_pstab+k)->n_desc);//if(prold) ///////////////////////////
//				{
//					if (str_old!="") 
//						str=str_old;
//				}
					str=str+":"+str1;
				for(;;)
				{
					i1=str.Find('/'); if(i1==(-1)) break;
					str.SetAt(i1,'\\');
				}
				
				return(0);
			}
////////////////////////////////////////////////////////////////
			if(adr>=(t_pstab+k)->n_value)
			{
			nom1=(t_pstab+k)->n_desc;
			
			}
			if((adr)<((t_pstab+k)->n_value))
			{
			
				str1.Format("%d",nom1);
				if(nom1==0) return 1;if(prold)
									{
					if (str_old!="")
						str=str_old;
				}
					str=str+":"+str1;
				for(;;)
				{
					i1=str.Find('/'); if(i1==(-1)) break;
					str.SetAt(i1,'\\');
				}
				return(0);
			}
			nom=(t_pstab+k)->n_desc;

				start_adr=(t_pstab+k)->n_value;
				continue;
			}
		}
	}
		/// на новую подсекцию
	t_pstab+=(kolstr+1); t_pstabst +=lsek;
	}
	return(1);
}

//////////////////////////////////////////////////////////////////////////
