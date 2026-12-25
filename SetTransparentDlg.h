#pragma once


#include "PictureCtrlEx.h"
#include "ImageProc.h"
#include "EditEx.h"

// CSetTransparentDlg ダイアログ

class CSetTransparentDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSetTransparentDlg)

public:
//	bool m_bByImage;
	CImage m_image;
	CImage m_imageTransparent;
	void SetAlpha();
	double m_dH_Max;
	double m_dH_Min;
	double m_dS_Max;
	double m_dS_Min;
	double m_dV_Max;
	double m_dV_Min;

	CImage m_imageColor1;
	CImage m_imageColor2;
	CPictureCtrlEx m_pictureBefore;
	CPictureCtrlEx m_pictureAfter;
	CPictureCtrlEx m_pictureColor1;
	CPictureCtrlEx m_pictureColor2;

	int m_iUniAlpha;
	CEditEx m_editUniAlpha;
	CEditEx m_edit_H_Min;
	CEditEx m_edit_H_Max;
	CEditEx m_edit_S_Min;
	CEditEx m_edit_S_Max;
	CEditEx m_edit_V_Min;
	CEditEx m_edit_V_Max;
	CString m_sEditUniAlpha;
	CString m_sEdit_H_Min;
	CString m_sEdit_H_Max;
	CString m_sEdit_S_Min;
	CString m_sEdit_S_Max;
	CString m_sEdit_V_Min;
	CString m_sEdit_V_Max;

	void SetValueByImg();
	void SetValueByText(const double dH_min, const double dH_max, const double dS_min, const double dS_max, const double dV_min, const double dV_max);
	CSetTransparentDlg(CWnd* pParent = NULL);   // 標準コンストラクター
	virtual ~CSetTransparentDlg();

// ダイアログ データ
	enum { IDD = IDD_DIALOG_SET_TRANSPARENT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedOk();
	afx_msg void OnChangeSetTransparentEditAlpha();
//	afx_msg void OnChangeSetTransparentEditHMax();
//	afx_msg void OnChangeSetTransparentEditHMin();
//	afx_msg void OnChangeSetTransparentEditSMax();
//	afx_msg void OnChangeSetTransparentEditSMin();
//	afx_msg void OnChangeSetTransparentEditVMax();
//	afx_msg void OnChangeSetTransparentEditVMin();
	afx_msg void OnBnClickedSetTransparentButtonSetHsv();
	afx_msg void OnBnClickedSetTransparentButtonAllColor();
};
