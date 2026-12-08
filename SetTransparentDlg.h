#pragma once


#include "PictureCtrlEx.h"
#include "ImageProc.h"
#include "EditEx.h"

// CSetTransparentDlg ダイアログ

class CSetTransparentDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSetTransparentDlg)

public:
	CImage m_image;
	CImage m_imageTransparent;

	double dH_Max;
	double dH_Min;
	double dS_Max;
	double dS_Min;
	double dV_Max;
	double dV_Min;

	CImage m_imageColor1;
	CImage m_imageColor2;
	CPictureCtrlEx m_pictureBefore;
	CPictureCtrlEx m_pictureAfter;
	CPictureCtrlEx m_pictureColor1;
	CPictureCtrlEx m_pictureColor2;

	int m_iUniAlpha;
	CEditEx m_editUniAlpha;
	CString m_sEditUniAlpha;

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
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedOk();
	afx_msg void OnChangeSetTransparentEditAlpha();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
};
