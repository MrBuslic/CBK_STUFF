
/* Symbol table entry */
typedef unsigned int UINT;
typedef unsigned char UCHAR;
typedef unsigned short USHORT;


typedef struct {
  UINT	st_name;		/* Symbol name, index in string tbl */
  UINT	st_value;		/* Value of the symbol */
  UINT	st_size;		/* Associated symbol size */
  UCHAR	st_info;		/* Type and binding attributes */
  UCHAR	st_other;		/* No defined meaning, 0 */
  USHORT	st_shndx;		/* Associated section index */
} Elf32_External_Sym;

typedef struct {
	UINT	n_strx;	        // смещение в stabst
	UCHAR	n_type;		// тип
	UCHAR	n_other;	// =0
	USHORT	n_desc;		// обычно - номер строки
	UINT	n_value;	// обычно - адрес
} Elf32_stab;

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
} Srom;

typedef struct {
	UINT offset;
	UINT type;
	UINT shift;
	UINT len;
} About_t;