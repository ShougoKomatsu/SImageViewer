#include "stdafx.h"
#pragma once 

#include "PictureCtrlEx.h"

BEGIN_MESSAGE_MAP(CPictureCtrlEx, CStatic)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_SETCURSOR()
END_MESSAGE_MAP()



void CPictureCtrlEx::OnLButtonDown(UINT nFlags, CPoint point)
{
	view.OnLButtonDown(nFlags, point, &m_image, this);
//	Refresh();
	CStatic::OnLButtonDown(nFlags, point);
}


void CPictureCtrlEx::OnLButtonUp(UINT nFlags, CPoint point)
{
	CPoint point_v;
	view.OnLButtonUp(nFlags, point,true, &m_image, this, &point_v);
	Refresh();
	CStatic::OnLButtonUp(nFlags, point);
}

void CPictureCtrlEx::OnMouseMove(UINT nFlags, CPoint point)
{
	view.OnMouseMove(nFlags, point, &m_image, this);
	Refresh();
	CStatic::OnMouseMove(nFlags, point);
}
static int iIDLast=0;
void CPictureCtrlEx::OnPaint()
{
	if(m_bPaint==false){return;}
	//	if(iID==iIDLast){return;}
	//	iIDLast=iID;
	CPaintDC dc(this);
	CDC* pDC = this->GetDC();

	CRect rc;
	GetClientRect(&rc);

	if (m_image.GetCurrentProcess()->IsNull()==true){return;}

	double dZoom=min(rc.Width()/(m_image.GetWidth()*1.0),rc.Height()/(m_image.GetHeight()*1.0));

	CImage imgZoomed;

	CPoint point_v_dummy;
	view.ZoomChange(0, 0, m_image.GetHeight()-1, m_image.GetWidth()-1, false, &m_image, this, &point_v_dummy);
	view.GetScrollSetting(&(m_image.scr));
	view.OnDraw(this, pDC, &m_image);
}
void CPictureCtrlEx::Refresh()
{
	if(m_bPaint==false){return;}
	OnPaint();
	Invalidate();
}

BOOL CPictureCtrlEx::PreTranslateMessage(MSG* pMsg)
{
	return CStatic::PreTranslateMessage(pMsg);
}


void CPictureCtrlEx::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC dc;
	dc.Attach(lpDrawItemStruct->hDC);

	dc.Detach();
}


BOOL CPictureCtrlEx::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	// TODO: ここにメッセージ ハンドラー コードを追加するか、既定の処理を呼び出します。
	
	if(view.OnSetCursor(pWnd, nHitTest, message)==TRUE){return TRUE;}
	return CStatic::OnSetCursor(pWnd, nHitTest, message);
}
