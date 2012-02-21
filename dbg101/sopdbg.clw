; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CAboutDlg
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "sopdbg.h"
LastPage=0

ClassCount=30
Class1=CBp
Class2=CCrystalEditView
Class3=CCrystalTextBuffer
Class4=CCrystalTextView
Class5=CEditReplaceDlg
Class6=CFindTextDlg
Class7=CChildFrame
Class8=CClientSocket
Class9=CComandBar
Class10=CConf
Class11=CDiadma
Class12=CDIAGLOB
Class13=Cdisloc
Class14=CDism
Class15=CDismBar
Class16=CDm
Class17=CDr
Class18=CLdbgApp
Class19=CLdbgView
Class20=CLVEdit
Class21=CListEditView
Class22=CMainFrame
Class23=CModel
Class24=CMulti
Class25=CNewmem
Class26=CRf
Class27=CAboutDlg
Class28=CLdbgDoc
Class29=CTrModel
Class30=CWatchDlg

ResourceCount=16
Resource1=IDR_LDBGTYPE
Resource2=IDD_SBP
Resource3=IDR_MAINFRAME
Resource4=IDD_DIADMA
Resource5=IDD_MULTI
Resource6=IDD_ABOUTBOX
Resource7=IDD_COMMAND
Resource8=IDD_DR
Resource9=IDD_MF
Resource10=IDD_DIAMEM
Resource11=IDD_DCONF
Resource12=IDD_DISGLOB
Resource13=IDD_RF
Resource14=IDR_EDIT_MENU
Resource15=IDD_DISLOC
Resource16=IDR_DIALOG_ACCEL

[CLS:CBp]
Type=0
BaseClass=CDialog
HeaderFile=Bp.h
ImplementationFile=Bp.cpp

[CLS:CCrystalEditView]
Type=0
BaseClass=CCrystalTextView
HeaderFile=CCrystalEditView.h
ImplementationFile=CCrystalEditView.cpp

[CLS:CCrystalTextBuffer]
Type=0
BaseClass=CCmdTarget
HeaderFile=CCrystalTextBuffer.h
ImplementationFile=CCrystalTextBuffer.cpp

[CLS:CCrystalTextView]
Type=0
BaseClass=CView
HeaderFile=CCrystalTextView.h
ImplementationFile=CCrystalTextView.cpp

[CLS:CEditReplaceDlg]
Type=0
BaseClass=CDialog
HeaderFile=CEditReplaceDlg.h
ImplementationFile=CEditReplaceDlg.cpp

[CLS:CFindTextDlg]
Type=0
BaseClass=CDialog
HeaderFile=CFindTextDlg.h
ImplementationFile=CFindTextDlg.cpp

[CLS:CChildFrame]
Type=0
BaseClass=CMDIChildWnd
HeaderFile=ChildFrm.h
ImplementationFile=ChildFrm.cpp

[CLS:CClientSocket]
Type=0
BaseClass=CSocket
HeaderFile=ClientSocket.h
ImplementationFile=ClientSocket.cpp

[CLS:CComandBar]
Type=0
BaseClass=CMRCSizeDialogBar
HeaderFile=ComandBar.h
ImplementationFile=ComandBar.cpp

[CLS:CConf]
Type=0
BaseClass=CDialog
HeaderFile=Conf.h
ImplementationFile=Conf.cpp

[CLS:CDiadma]
Type=0
BaseClass=CDialog
HeaderFile=Diadma.h
ImplementationFile=Diadma.cpp

[CLS:CDIAGLOB]
Type=0
BaseClass=CDialog
HeaderFile=DIAGLOB.h
ImplementationFile=DIAGLOB.cpp

[CLS:Cdisloc]
Type=0
BaseClass=CDialog
HeaderFile=disloc.h
ImplementationFile=disloc.cpp

[CLS:CDism]
Type=0
BaseClass=CDialog
HeaderFile=Dism.h
ImplementationFile=Dism.cpp

[CLS:CDismBar]
Type=0
BaseClass=CMRCSizeDialogBar
HeaderFile=DismBar.h
ImplementationFile=DismBar.cpp

[CLS:CDm]
Type=0
BaseClass=CDialog
HeaderFile=Dm.h
ImplementationFile=Dm.cpp

[CLS:CDr]
Type=0
BaseClass=CDialog
HeaderFile=Dr.h
ImplementationFile=Dr.cpp

[CLS:CLdbgApp]
Type=0
BaseClass=CWinApp
HeaderFile=Ldbg.h
ImplementationFile=sopdbg.cpp

[CLS:CLdbgView]
Type=0
BaseClass=CCrystalEditView
HeaderFile=LdbgView.h
ImplementationFile=sopdbgView.cpp

[CLS:CLVEdit]
Type=0
BaseClass=CEdit
HeaderFile=ListEditView.h
ImplementationFile=ListEditView.cpp

[CLS:CListEditView]
Type=0
BaseClass=CListCtrl
HeaderFile=ListEditView.h
ImplementationFile=ListEditView.cpp

[CLS:CMainFrame]
Type=0
BaseClass=CMDIFrameWnd
HeaderFile=MainFrm.h
ImplementationFile=MainFrm.cpp

[CLS:CModel]
Type=0
BaseClass=CDialog
HeaderFile=Model.h
ImplementationFile=Model.cpp

[CLS:CMulti]
Type=0
BaseClass=CDialog
HeaderFile=Multi.h
ImplementationFile=Multi.cpp

[CLS:CNewmem]
Type=0
BaseClass=CDialog
HeaderFile=Newmem.h
ImplementationFile=Newmem.cpp

[CLS:CRf]
Type=0
BaseClass=CDialog
HeaderFile=Rf.h
ImplementationFile=Rf.cpp

[CLS:CAboutDlg]
Type=0
BaseClass=CDialog
HeaderFile=sopdbg.cpp
ImplementationFile=sopdbg.cpp
LastObject=CAboutDlg

[CLS:CLdbgDoc]
Type=0
BaseClass=CDocument
HeaderFile=sopdbgDoc.h
ImplementationFile=sopdbgDoc.cpp

[CLS:CTrModel]
Type=0
BaseClass=CWinThread
HeaderFile=TrModel.h
ImplementationFile=TrModel.cpp

[CLS:CWatchDlg]
Type=0
BaseClass=CDialog
HeaderFile=WatchDlg.h
ImplementationFile=WatchDlg.cpp

[DLG:IDD_SBP]
Type=1
Class=CBp
ControlCount=4
Control1=IDO,button,1073807361
Control2=IDC_DELBP,button,1342242816
Control3=IDC_DELALL,button,1342242816
Control4=IDC_COMBP,listbox,1352728963

[DLG:IDD_EDIT_REPLACE]
Type=1
Class=CEditReplaceDlg

[DLG:IDD_EDIT_FIND]
Type=1
Class=CFindTextDlg

[DLG:IDD_DCONF]
Type=1
Class=CConf
ControlCount=8
Control1=IDOK,button,1342242817
Control2=IDC_MOD,button,1342308361
Control3=IDC_NOMOD,button,1342177289
Control4=IDC_STATIC,button,1342177287
Control5=IDC_STATIC,button,1342177287
Control6=IDC_POTOK,button,1342308361
Control7=IDC_SIMV,button,1342177289
Control8=IDC_EDIT,edit,1350631552

[DLG:IDD_DIADMA]
Type=1
Class=CDiadma
ControlCount=9
Control1=IDO,button,1073807361
Control2=IDC_EDITA,edit,1350631552
Control3=IDC_EDITD,edit,1350631552
Control4=IDC_R,button,1342242816
Control5=IDC_W,button,1342242816
Control6=IDC_PR,button,1342242816
Control7=IDC_PW,button,1342242816
Control8=IDC_STATIC,static,1342308352
Control9=IDC_STATIC,static,1342308352

[DLG:IDD_DISGLOB]
Type=1
Class=CDIAGLOB
ControlCount=5
Control1=IDO,button,1073807361
Control2=IDC_BNEW,button,1342242817
Control3=IDC_NEWLINE,button,1342242816
Control4=IDC_NEWEDIT,edit,1350631552
Control5=IDC_HEX,button,1342246915

[DLG:IDD_DISLOC]
Type=1
Class=Cdisloc
ControlCount=6
Control1=IDO,button,1073807361
Control2=IDC_STATIC,static,1342308352
Control3=IDC_STATIC,static,1342308352
Control4=IDC_EFUN,edit,1350631552
Control5=IDC_EFAIL,edit,1350631552
Control6=IDC_LLOC,SysListView32,1082196749

[DLG:IDD_DIALOG2]
Type=1
Class=CDism

[DLG:IDD_MF]
Type=1
Class=CDm
ControlCount=4
Control1=IDO,button,1073807361
Control2=IDC_EM,edit,1350631552
Control3=IDC_OKM,button,1342242817
Control4=IDC_PLM,button,1342242816

[DLG:IDD_DR]
Type=1
Class=CDr
ControlCount=2
Control1=IDO,button,1073807361
Control2=IDC_LIST1,SysListView32,1082196749

[DLG:IDD_DIALOG1]
Type=1
Class=CModel

[DLG:IDD_MULTI]
Type=1
Class=CMulti
ControlCount=3
Control1=IDOK,button,1342242817
Control2=IDCANCEL,button,1342242816
Control3=IDC_POINTS,listbox,1352728961

[DLG:IDD_DIAMEM]
Type=1
Class=CNewmem
ControlCount=3
Control1=IDO,button,1073807360
Control2=IDC_BUTOK,button,1342242817
Control3=IDC_EDITMEM,edit,1350631552

[DLG:IDD_RF]
Type=1
Class=CRf
ControlCount=3
Control1=IDO,button,1073807361
Control2=IDC_ER,edit,1350631552
Control3=IDC_OKR,button,1342242817

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=4
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308480
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889

[DLG:IDD_WATCH_DIALOG]
Type=1
Class=CWatchDlg

[DLG:IDD_COMMAND]
Type=1
Class=?
ControlCount=6
Control1=IDO,button,1073807361
Control2=IDC_COMBO,combobox,1344340290
Control3=IDC_DIR,button,1342242817
Control4=IDC_STOP,button,1476460544
Control5=IDC_TA,button,1342242816
Control6=IDC_LINE,button,1342242816

[TB:IDR_MAINFRAME]
Type=1
Class=?
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_FILE_SAVE
Command4=ID_EDIT_CUT
Command5=ID_EDIT_COPY
Command6=ID_EDIT_PASTE
Command7=ID_FILE_PRINT
Command8=IDD_INTER
Command9=IDD_RESET
Command10=ID_STOP
Command11=ID_GO
Command12=ID_APP_ABOUT
Command13=ID_CONTEXT_HELP
CommandCount=13

[MNU:IDR_MAINFRAME]
Type=1
Class=?
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_OPEN_WRITE
Command4=ID_FILE_PRINT_SETUP
Command5=ID_FILE_MRU_FILE1
Command6=ID_APP_EXIT
Command7=ID_VIEW_TOOLBAR
Command8=ID_VIEW_STATUS_BAR
Command9=ID_STD
Command10=ID_DR
Command11=ID_DM
Command12=ID_MEM
Command13=ID_DL
Command14=ID_STEP
Command15=ID_NEXT
Command16=ID_GOCUR
Command17=ID_CONTIN
Command18=IDD_DMA
Command19=IDD_INTER
Command20=IDD_RESET
Command21=ID_STOP
Command22=ID_GO
Command23=ID_HELP_FINDER
Command24=ID_APP_ABOUT
CommandCount=24

[MNU:IDR_LDBGTYPE]
Type=1
Class=?
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_OPEN_WRITE
Command4=ID_FILE_CLOSE
Command5=ID_FILE_SAVE
Command6=ID_FILE_SAVE_AS
Command7=ID_FILE_PRINT
Command8=ID_FILE_PRINT_PREVIEW
Command9=ID_FILE_PRINT_SETUP
Command10=ID_FILE_MRU_FILE1
Command11=ID_APP_EXIT
Command12=ID_EDIT_UNDO
Command13=ID_EDIT_SELECT_ALL
Command14=ID_EDIT_CUT
Command15=ID_EDIT_COPY
Command16=ID_EDIT_PASTE
Command17=ID_EDIT_FIND
Command18=ID_EDIT_REPEAT
Command19=ID_VIEW_TOOLBAR
Command20=ID_VIEW_STATUS_BAR
Command21=ID_STD
Command22=ID_DR
Command23=ID_DM
Command24=ID_MEM
Command25=ID_DL
Command26=ID_STEP
Command27=ID_NEXT
Command28=ID_GOCUR
Command29=ID_CONTIN
Command30=ID_BR
Command31=ID_TBR
Command32=ID_DE
Command33=ID_RES
Command34=IDD_DMA
Command35=IDD_INTER
Command36=IDD_RESET
Command37=ID_STOP
Command38=ID_GO
Command39=ID_WINDOW_NEW
Command40=ID_WINDOW_CASCADE
Command41=ID_WINDOW_TILE_HORZ
Command42=ID_WINDOW_ARRANGE
Command43=ID_HELP_FINDER
Command44=ID_APP_ABOUT
CommandCount=44

[MNU:IDR_EDIT_MENU]
Type=1
Class=?
Command1=ID_EDIT_CUT
Command2=ID_EDIT_COPY
Command3=ID_EDIT_PASTE
Command4=ID_EDIT_SELECT_ALL
Command5=ID_BR
Command6=ID_TBR
Command7=ID_DE
Command8=ID_GOCUR
CommandCount=8

[ACL:IDR_MAINFRAME]
Type=1
Class=?
Command1=ID_EDIT_COPY
Command2=ID_FILE_NEW
Command3=ID_FILE_OPEN
Command4=ID_FILE_PRINT
Command5=ID_FILE_SAVE
Command6=ID_EDIT_PASTE
Command7=ID_EDIT_UNDO
Command8=ID_EDIT_CUT
Command9=ID_HELP
Command10=ID_CONTEXT_HELP
Command11=ID_NEXT_AC
Command12=ID_GOCURAC
Command13=ID_TBR
Command14=ID_STEP_AC
Command15=ID_DE
Command16=ID_RES
Command17=ID_CONTIN
Command18=ID_NEXT_PANE
Command19=ID_PREV_PANE
Command20=ID_BR
Command21=ID_EDIT_COPY
Command22=ID_EDIT_PASTE
Command23=ID_EDIT_CUT
Command24=ID_EDIT_UNDO
CommandCount=24

[ACL:IDR_DIALOG_ACCEL]
Type=1
Class=?
Command1=ID_D_COPY
Command2=ID_D_PASTE
Command3=ID_D_CUT
Command4=ID_D_COPY
Command5=ID_D_PASTE
Command6=ID_D_CUT
CommandCount=6

