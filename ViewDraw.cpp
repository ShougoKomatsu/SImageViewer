#include "stdafx.h"
#include "ViewDraw.h"
#include "CommonFunction.h"
//#include "MainFrm.h"

double g_dScale[SCALE_VAR_NUM] = 
{
	0.125000,
	0.162105,
	0.210224,
	0.272627,
	0.353553,
	0.458502,
	0.594604,
	0.771105,
	1.000000,
	1.296840,
	1.681793,
	2.181015,
	2.828427,
	3.668016,
	4.756828,
	6.168843,
	8.000000,
	10.374716,
	13.454343,
	17.448124,
	22.627417,
	29.344129,
	38.054628,
	49.350746,
	64.000000,
};




const int ViewDraw::GetScaleIndex()
{
	bool bFound=false;
	int iScaleIndex=0;
	for(int i=0; i<SCALE_VAR_NUM; i++)
	{
		if((this->m_dScale*0.9 < g_dScale[i]) && (this->m_dScale*1.1 > g_dScale[i]))
		{
			iScaleIndex=i;
			bFound=true;
			break;
		}
	}
	if(bFound==false)
	{
		for(int i=0; i<SCALE_VAR_NUM-1; i++)
		{
			if(this->m_dScale < sqrt(g_dScale[0]*g_dScale[1])){iScaleIndex=0; bFound=true; break;}
		}
	}
	if(bFound==false){iScaleIndex=SCALE_VAR_NUM-1;}
	return iScaleIndex;
}
void ViewDraw::GetScrollSetting(ScrollSetting* scr)
{
	scr->m_dDispOriginC_tv=this->m_dDispOriginC_tv;
	scr->m_dDispOriginR_tv=this->m_dDispOriginR_tv;
	scr->m_iScaleIndex = GetScaleIndex();
}

const bool ViewDraw::ZoomChangeAbs(const int iScaleIndex_in, const PanImage* panImg, CWnd* wnd, CPoint* ppont_v)
{
	if(iScaleIndex_in<0){return false;}
	if(iScaleIndex_in>=SCALE_VAR_NUM){return false;}

	return ZoomChangeAbs(g_dScale[iScaleIndex_in], panImg, wnd, ppont_v);
}
const bool ViewDraw::ZoomChange(const int iChange,  const PanImage* panImg,  CWnd* wnd, CPoint* ppoint_v)
{
	int iScaleIndex = GetScaleIndex() + iChange;
	if((iScaleIndex >= SCALE_VAR_NUM-1)&&(iChange>0)){return false;}
	if((iScaleIndex <= 0)&&(iChange<0)){return false;}

	return ZoomChangeAbs(g_dScale[iScaleIndex], panImg, wnd, ppoint_v);
}

const int ViewDraw::GetClientHeight(CWnd* wnd)
{
	CRect rectClient;
	wnd->GetClientRect(&rectClient);
	return rectClient.Height();
}

const int ViewDraw::GetClientWidth(CWnd* wnd)
{
	CRect rectClient;
	wnd->GetClientRect(&rectClient);
	return rectClient.Width();
}

const bool ViewDraw::ZoomChangeAbs(const double dScale_in, const PanImage* panImg, CWnd* wnd, CPoint* ppoint_v)
{
	int iHeight_v = GetClientHeight(wnd);
	int iWidth_v = GetClientWidth(wnd);
	if(dScale_in<0){return false;}

	double dOldDispOriginR_tv = GetDispOriginR_tv();
	double dOldDispOriginC_tv = GetDispOriginC_tv();
	const CImage* cimg=panImg->GetCurrentProcess();
	int iWidth_i = max(0,cimg->GetWidth());
	int iHeight_i = max(0,cimg->GetHeight());

	double dNewDispOriginC_tv = 0;
	double dNewDispOriginR_tv = 0;

	double dOldScale = m_dScale;
	m_dScale = dScale_in;
	double dNewWidth_tv = iWidth_i*m_dScale;
	double dNewHeight_tv = iHeight_i*m_dScale;
	
	if(dNewWidth_tv>iWidth_v)
	{
		double dOldCenterC_i = (dOldDispOriginC_tv +iWidth_v/2.0)/dOldScale;
		double dOldEndC_i = (dOldDispOriginC_tv +iWidth_v)/dOldScale;
		dNewDispOriginC_tv = max(0, min(dOldCenterC_i*m_dScale - iWidth_v/2.0, dOldEndC_i*m_dScale-iWidth_v));
	}
	if(dNewHeight_tv>iHeight_v)
	{
		double dOldCenterR_i = (dOldDispOriginR_tv +iHeight_v/2.0)/dOldScale;
		double dOldEndR_i = (dOldDispOriginR_tv +iHeight_v)/dOldScale;
		dNewDispOriginR_tv = max(0, min(dOldCenterR_i*m_dScale - iHeight_v/2.0, dOldEndR_i*m_dScale-iHeight_v));
	}

	SetGridEnableDesable();
	SetScroll(panImg, wnd);
	SetScrollPos((int)(dNewDispOriginR_tv), (int)(dNewDispOriginC_tv), panImg, wnd);
	wnd->Invalidate();

	CPoint point_v;
	GetCursorPos(&point_v);
	wnd->ScreenToClient(&point_v);
	ppoint_v->SetPoint(point_v.x, point_v.y);
	return true;
}


const bool ViewDraw::ZoomChange(const int iMousePosR_v, const int iMousePosC_v, const double dScale_in, const PanImage* panImg,  CWnd* wnd, CPoint* ppoint_v)
{
	int iHeight_v = GetClientHeight(wnd);
	int iWidth_v = GetClientWidth(wnd);
	int iScaleIndex = GetScaleIndex();
	if(dScale_in<0){return false;}

	double dMousePosR_tv = iMousePosR_v + GetDispOriginR_tv();
	double dMousePosC_tv = iMousePosC_v + GetDispOriginC_tv();

	double dMousePosR_i = dMousePosR_tv/g_dScale[iScaleIndex];
	double dMousePosC_i = dMousePosC_tv/g_dScale[iScaleIndex];


	double dOldDispOriginR_tv = GetDispOriginR_tv();
	double dOldDispOriginC_tv = GetDispOriginC_tv();
	const CImage* cimg=panImg->GetCurrentProcess();
	int iWidth_i = max(0,cimg->GetWidth());
	int iHeight_i = max(0,cimg->GetHeight());

	double dNewDispOriginC_tv = 0;
	double dNewDispOriginR_tv = 0;

	m_dScale=dScale_in;
	double dNewWidth_tv = iWidth_i*m_dScale;
	double dNewHeight_tv = iHeight_i*m_dScale;

	if(dNewWidth_tv>iWidth_v)
	{
		double dNewMousePosC_tv = dMousePosC_i*m_dScale;
		dNewDispOriginC_tv = max(0, (dNewMousePosC_tv-iMousePosC_v));
	}

	if(dNewHeight_tv>iHeight_v)
	{
		double dNewMousePosR_tv = dMousePosR_i*m_dScale;
		dNewDispOriginR_tv = max(0, dNewMousePosR_tv-iMousePosR_v);
	}

	SetGridEnableDesable();
	SetScroll(panImg, wnd);
	SetScrollPos((int)(dNewDispOriginR_tv), (int)(dNewDispOriginC_tv), panImg, wnd);
	wnd->Invalidate();

	CPoint point_v;
	GetCursorPos(&point_v);
	wnd->ScreenToClient(&point_v);
	ppoint_v->SetPoint(point_v.x, point_v.y);
	return true;
}

const bool ViewDraw::ZoomChange(const int iMousePosR_v, const int iMousePosC_v, const int iChange, const PanImage* panImg,  CWnd* wnd, CPoint* point_v)
{
	int iScaleIndex = GetScaleIndex() + iChange;
	if((iScaleIndex >= SCALE_VAR_NUM)&&(iChange>0)){return false;}
	if((iScaleIndex <= 0)&&(iChange<0)){return false;}

	return ZoomChange(iMousePosR_v, iMousePosC_v, g_dScale[iScaleIndex], panImg,  wnd, point_v);
}

const bool ViewDraw::ZoomChange(const int iR0_i, const int iC0_i, const int iR1_i, const int iC1_i, const bool bStepped, const PanImage* panImg,  CWnd* wnd, CPoint* ppoint_v)
{
	int iHeight_v = GetClientHeight(wnd);
	int iWidth_v = GetClientWidth(wnd);

	if(bStepped==true)
	{
		int iNewScaleIndex = 0;
		for(int i = SCALE_VAR_NUM-1; i >= 0; i--)
		{
			if((iHeight_v>(iR1_i-iR0_i+1)*g_dScale[i]) && (iWidth_v>(iC1_i-iC0_i+1)*g_dScale[i]))
			{
				iNewScaleIndex = i;
				break;
			}
		}
		if(iNewScaleIndex >= SCALE_VAR_NUM-1){iNewScaleIndex = SCALE_VAR_NUM-1;}
		if(iNewScaleIndex <= 0){iNewScaleIndex = 0;}
		m_dScale = g_dScale[iNewScaleIndex];
	}
	else
	{
		m_dScale = min(iHeight_v/(iR1_i-iR0_i+1.0), iWidth_v/(iC1_i-iC0_i+1.0));
	}

	double dNewCenterR_i = (iR0_i + iR1_i)/2.0;
	double dNewCenterC_i = (iC0_i + iC1_i)/2.0;
	double dNewCenterR_tv = dNewCenterR_i*m_dScale;
	double dNewCenterC_tv = dNewCenterC_i*m_dScale;

	
	double dNewDispOriginR_tv = max(0, dNewCenterR_tv-iHeight_v/2.0);
	double dNewDispOriginC_tv = max(0, dNewCenterC_tv-iWidth_v/2.0);



	SetGridEnableDesable();
	SetScroll(panImg, wnd);
	SetScrollPos((int)(dNewDispOriginR_tv), (int)(dNewDispOriginC_tv), panImg, wnd);
	wnd->Invalidate();

	CPoint point_v;
	GetCursorPos(&point_v);
	wnd->ScreenToClient(&point_v);
	ppoint_v->SetPoint(point_v.x, point_v.y);
	return true;
}

void ViewDraw::SetScrollPos(const int iR_tv, const int iC_tv, const PanImage* panImg,  CWnd* wnd)
{		
	if(wnd==NULL){return;}
	SCROLLINFO si;

	wnd->SetScrollInfo(SB_VERT, &si);
	if(si.nPage>0)
	{
		int iNewPos_scl = (int)(iR_tv*(si.nMax-si.nPage+1.0)/(si.nMax *1.0));
		SetDispOriginR_tv(iR_tv);
		si.nPos = (int)(max(si.nMin,min(si.nMax-si.nPage+1.0,iNewPos_scl) ));;
		wnd->SetScrollInfo(SB_VERT, &si, TRUE);
	}

	wnd->GetScrollInfo(SB_HORZ, &si);
	if(si.nPage>0)
	{
		int iNewPos_scl = (int)(iC_tv*(si.nMax-si.nPage+1.0)/(si.nMax *1.0));
		SetDispOriginC_tv(iC_tv);
		si.nPos = (int)(max(si.nMin,min(si.nMax-si.nPage+1.0, iNewPos_scl) )); 
		wnd->SetScrollInfo(SB_HORZ, &si, TRUE);
	}
}
void ViewDraw::ToggleValueMode()
{
	if(m_bValue == true)
	{
		m_bValue = false;
		return;
	}
	m_bValue = true;
}
void ViewDraw::ToggleRGBSeparate()
{
	if(m_bRGB_Separate == true)
	{
		m_bRGB_Separate = false;
		return;
	}
	m_bRGB_Separate = true;
}
void ViewDraw::ToggleGridMode(const int iGrid)
{
	if(GetGridMode() == iGrid)
	{
		m_iGrid = ID_TOOLBAR_GRID_NONE;
		return;
	}
	m_iGrid = iGrid;
}

void ViewDraw::GetSizeIfNoBar(int* iHeightIfNoBar_v, int* iWidthIfNoBar_v, CWnd* wnd)
{
	int iHeight_v = GetClientHeight(wnd);
	int iWidth_v = GetClientWidth(wnd);
	int iBarWidth = ::GetSystemMetrics(SM_CYHSCROLL);
	int iBarHeight = ::GetSystemMetrics(SM_CXVSCROLL);
	*iHeightIfNoBar_v = iHeight_v+(m_bCBar ? iBarHeight : 0);
	*iWidthIfNoBar_v = iWidth_v+(m_bRBar ? iBarWidth : 0);
}

void ViewDraw::OnLButtonDown(UINT nFlags, CPoint point_v,  const PanImage* panImg,  CWnd* wnd)
{
	wnd->SetCapture(); 
	m_bDragging = true;
	SetPointStart_v(point_v); 
}
void ViewDraw::OnLButtonUp(UINT nFlags, CPoint point_v, const bool bZoomStepped, const PanImage* panImg,  CWnd* wnd, CPoint* ppoint)
{
	if (m_bDragging == TRUE) 
	{
		ReleaseCapture(); 
		m_bDragging = false; 

		CRect rect_i=GetRect_i();
		if(GetPointStart_v() == point_v)
		{
			if(m_enumMouseMode == CHANGE_B){return;}
			if(m_enumMouseMode == CHANGE_L){return;}
			if(m_enumMouseMode == CHANGE_R){return;}
			if(m_enumMouseMode == CHANGE_U){return;}
			if(m_enumMouseMode == CHANGE_LB){return;}
			if(m_enumMouseMode == CHANGE_LU){return;}
			if(m_enumMouseMode == CHANGE_RB){return;}
			if(m_enumMouseMode == CHANGE_RU){return;}

			CRect rect_v;
			rect_v = i_to_v(&rect_i);
			if((point_v.y >= rect_v.top)&&(point_v.y <= rect_v.bottom)&&(point_v.x >= rect_v.left)&&(point_v.x <= rect_v.right) && (m_enumMouseMode == CHANGE_ZOOMUP))
			{
				ZoomChange(rect_i.top, rect_i.left, rect_i.bottom,rect_i.right, bZoomStepped, panImg, wnd, ppoint);
				SetRect_v(NULL);
				SetRect_i(NULL);
				m_enumMouseMode = CHANGE_NONE;
				m_bRegionSelected = false;
				wnd->Invalidate();
				return;
			}
			SetRect_v(NULL);
			SetRect_i(NULL);
			m_bRegionSelected = false;
			wnd->Invalidate();
			return;
		}
		rect_i = v_to_i(&(GetRect_v()));
		rect_i.left = max(0,rect_i.left);
		rect_i.top = max(0,rect_i.top);
		SetRect_i(&rect_i);
		SetRect_v(NULL);
		m_bRegionSelected = true;
		wnd->Invalidate();
	}
	return;
}
void ViewDraw::OnScroll(int iSB, int nSBCode, int nPos, const PanImage* panImg, CWnd* wnd)
{

	if((iSB == SB_VERT) && (m_bRBar == false)){return ;}
	if((iSB == SB_HORZ) && (m_bCBar == false)){return ;}

	int iHeight_v = GetClientHeight(wnd);
	int iWidth_v = GetClientWidth(wnd);

	int iBarWidth = ::GetSystemMetrics(SM_CYHSCROLL);
	int iBarHeight = ::GetSystemMetrics(SM_CXVSCROLL);
	const CImage* cimg=panImg->GetCurrentProcess();
	int iWidth_i = max(0,cimg->GetWidth());
	int iHeight_i = max(0,cimg->GetHeight());
	int iScaleIndex = GetScaleIndex();

	int iWidth_tv = (int)(iWidth_i*g_dScale[iScaleIndex]);
	int iHeight_tv = (int)(iHeight_i*g_dScale[iScaleIndex]);



	int iHeightIfNoBar_v = iHeight_v+(m_bCBar ? iBarHeight : 0);
	int iWidthIfNoBar_v = iWidth_v+(m_bRBar ? iBarWidth : 0);


	SCROLLINFO si;
	wnd->GetScrollInfo(iSB,&si);
	if(si.nPage == 0){return ;}

	int iPageSize = si.nPage;
	int iMin = si.nMin;
	int iMax = si.nMax;
	int iTrackPos = si.nTrackPos ;
	int iOldPos_scl;
	if(iSB == SB_VERT)
	{
		iOldPos_scl = (int)(GetDispOriginR_tv()*(iMax-iPageSize+1.0)/(iMax*1.0));
	}
	else
	{
		iOldPos_scl = (int)(GetDispOriginC_tv()*(iMax-iPageSize+1.0)/(iMax*1.0));
	}


	int iStep;
	if(g_dScale[iScaleIndex] == 64)	{iStep = 64;}
	else{iStep = max(int(g_dScale[iScaleIndex]),(int)(iPageSize/8.0));}

	int iNewPos_scl;
	switch (nSBCode)
	{
	case SB_LINEUP:		{iNewPos_scl = max(iMin, iOldPos_scl-iStep); break;}
	case SB_LINEDOWN:	{iNewPos_scl = min(iMax-iPageSize+1, iOldPos_scl+iStep); break;}
	case SB_PAGEUP:		{iNewPos_scl = max(iMin, iOldPos_scl-iPageSize); break;}
	case SB_PAGEDOWN:	{iNewPos_scl = min(iMax-iPageSize+1, iOldPos_scl+iPageSize); break;}
	case SB_THUMBTRACK:	{iNewPos_scl = max(iMin,min(iMax-iPageSize+1 , iTrackPos)); break;}
	default:{iNewPos_scl = iOldPos_scl; break;}
	}

	if(iSB == SB_VERT)
	{
		SetDispOriginR_tv(max(0, iMax*(iNewPos_scl*1.0)/(iMax-iPageSize+1.0)));
	}
	else
	{
		SetDispOriginC_tv(max(0, iMax*(iNewPos_scl*1.0)/(iMax-iPageSize+1.0)));
	}

	si.nPos = (iNewPos_scl); 
	wnd->SetScrollInfo(iSB, &si, TRUE);
	wnd->Invalidate();
}




const Line ViewDraw::v_to_i(const Line* line_v)
{
	Line line;
	if(line_v->bValid == false)
	{
		line.Init();
		return line;
	}

	int iCOrigin_tv = (int)(GetDispOriginC_tv());
	int iROrigin_tv = (int)(GetDispOriginR_tv());

	line.Set(
		((line_v->dR0+ iROrigin_tv) / GetScale()) +0.5
		,((line_v->dC0+ iCOrigin_tv) / GetScale()) +0.5
		,((line_v->dR0+ iROrigin_tv) / GetScale()) -0.5
		,((line_v->dC1+ iCOrigin_tv) / GetScale()) -0.5);

	double dTemp;
	dTemp=line.dR0;
	line.dR0=min(line.dR0, line.dR1);
	line.dR1=max(dTemp, line.dR1);

	dTemp=line.dC0;
	line.dC0=min(line.dC0, line.dC1);
	line.dC1=max(dTemp, line.dC1);
	return line;
}

const Line ViewDraw::i_to_v(const Line* line_i)
{
	Line line;
	if(line_i->bValid == false)
	{
		line.Init();
		return line;
	}

	int iCOrigin_tv = (int)GetDispOriginC_tv();
	int iROrigin_tv = (int)GetDispOriginR_tv();

	line.Set(
		((line_i->dR0) * GetScale())-iROrigin_tv
		,((line_i->dC0) * GetScale())-iCOrigin_tv
		,((line_i->dR1+1) * GetScale())-iROrigin_tv
		,((line_i->dC1+1 ) * GetScale())-iCOrigin_tv);

	return line;
}



const CRect ViewDraw::v_to_i(const CRect* rect_v)
{
	CRect rect_i;
	rect_i.SetRectEmpty();
	if(rect_v->IsRectNull() == TRUE)
	{
		return rect_i;
	}

	int iCOrigin_tv = (int)(GetDispOriginC_tv());
	int iROrigin_tv = (int)(GetDispOriginR_tv());

	rect_i.SetRect(
		(int)(((rect_v->left+ iCOrigin_tv) / m_dScale) +0.5)
		,(int)(((rect_v->top+ iROrigin_tv) / m_dScale) +0.5)
		,(int)(((rect_v->right+ iCOrigin_tv) / m_dScale) -0.5)
		,(int)(((rect_v->bottom+ iROrigin_tv) / m_dScale) -0.5));
	if(rect_i.right<rect_i.left){rect_i.right = rect_i.left;}
	if(rect_i.bottom<rect_i.top){rect_i.bottom = rect_i.top;}
	return rect_i;
}

const CRect ViewDraw::i_to_v(const CRect* rect_i)
{
	CRect rect_v;
	if(rect_i->IsRectNull() == TRUE)
	{
		rect_v.SetRectEmpty();
		return rect_v;
	}

	int iCOrigin_tv = (int)GetDispOriginC_tv();
	int iROrigin_tv = (int)GetDispOriginR_tv();

	rect_v.SetRect(
		(int)((rect_i->left ) * m_dScale)-iCOrigin_tv
		,(int)((rect_i->top ) * m_dScale)-iROrigin_tv
		,(int)((rect_i->right +1 ) * m_dScale)-iCOrigin_tv
		,(int)((rect_i->bottom +1) * m_dScale)-iROrigin_tv);

	return rect_v;
}

MOUSE_MODE ViewDraw::CheckRect(const CPoint* point_v, const CRect* rect_i)
{
	CRect rectTemp_v;
	rectTemp_v = i_to_v(rect_i);

	int iBoarder = 0;
	if(isNearTheBoarder(point_v->y, rectTemp_v.top,RECT_CHANGE_MARGIN_PIX) == true){iBoarder += 1;}
	if(isNearTheBoarder(point_v->x, rectTemp_v.left,RECT_CHANGE_MARGIN_PIX) == true){iBoarder += 2;}
	if(isNearTheBoarder(point_v->x, rectTemp_v.right,RECT_CHANGE_MARGIN_PIX) == true){iBoarder += 4;}
	if(isNearTheBoarder(point_v->y, rectTemp_v.bottom,RECT_CHANGE_MARGIN_PIX) == true){iBoarder += 8;}
	switch(iBoarder)
	{
	case 1:{if(isInTheRange(point_v->x,rectTemp_v.left,rectTemp_v.right) == true){return CHANGE_U;} break;}
	case 2:{if(isInTheRange(point_v->y,rectTemp_v.top,rectTemp_v.bottom) == true){return CHANGE_L;} break;}
	case 4:{if(isInTheRange(point_v->y,rectTemp_v.top,rectTemp_v.bottom) == true){return CHANGE_R;} break;}
	case 8:{if(isInTheRange(point_v->x,rectTemp_v.left,rectTemp_v.right) == true){return CHANGE_B;} break;}
	case 3:{return CHANGE_LU; break;}
	case 5:{return CHANGE_RU; break;}
	case 10:{return CHANGE_LB; break;}
	case 12:{return CHANGE_RB; break;}
	default:{break;}
	}
	if((point_v->y >= rectTemp_v.top)&&(point_v->y <= rectTemp_v.bottom)&&(point_v->x >= rectTemp_v.left)&&(point_v->x <= rectTemp_v.right))
	{
		return CHANGE_ZOOMUP;
	}

	return CHANGE_NONE;
}


MOUSE_MODE ViewDraw::CheckLine(const CPoint* point_v, const Line* line_i)
{
	Line lineTemp_v;
	lineTemp_v = i_to_v(line_i);

	int iBoarder = 0;
	if(isNearTheBoarder(point_v->y, lineTemp_v.dR0, RECT_CHANGE_MARGIN_PIX) == true){iBoarder += 1;}
	if(isNearTheBoarder(point_v->x, lineTemp_v.dC0, RECT_CHANGE_MARGIN_PIX) == true){iBoarder += 2;}
	if(isNearTheBoarder(point_v->x, lineTemp_v.dR1, RECT_CHANGE_MARGIN_PIX) == true){iBoarder += 4;}
	if(isNearTheBoarder(point_v->y, lineTemp_v.dC1, RECT_CHANGE_MARGIN_PIX) == true){iBoarder += 8;}
	switch(iBoarder)
	{
	case 1:{if(isInTheRange(point_v->x,lineTemp_v.dC0,lineTemp_v.dC1) == true){return CHANGE_LINE_UD;} break;}
	case 2:{if(isInTheRange(point_v->y,lineTemp_v.dR0,lineTemp_v.dR1) == true){return CHANGE_LINE_LR;} break;}
	case 4:{if(isInTheRange(point_v->x,lineTemp_v.dC0,lineTemp_v.dC1) == true){return CHANGE_LINE_UD;} break;}
	case 8:{if(isInTheRange(point_v->y,lineTemp_v.dR0,lineTemp_v.dR1) == true){return CHANGE_LINE_LR;} break;}
	case 3:{return CHANGE_LINE_1ST; break;}
	case 12:{return CHANGE_LINE_2ND; break;}
	default:{break;}
	}

	return CHANGE_NONE;
}

void ViewDraw::OnMouseMove(UINT nFlags, CPoint point_v, const PanImage* panImg,  CWnd* wnd)
{


	if (m_bDragging == true) 
	{ 
		switch(m_enumMouseMode)
		{
		case CHANGE_U: {CRect rectTemp_v = i_to_v(&m_Rect_i); m_Rect_v = CRect(CPoint(rectTemp_v.left,point_v.y), CPoint(rectTemp_v.right,rectTemp_v.bottom)); m_bModified[0]=true;break;}
		case CHANGE_B: {CRect rectTemp_v = i_to_v(&m_Rect_i); m_Rect_v = CRect(CPoint(rectTemp_v.left,rectTemp_v.top), CPoint(rectTemp_v.right,point_v.y)); m_bModified[2]=true;break;}
		case CHANGE_L: {CRect rectTemp_v = i_to_v(&m_Rect_i); m_Rect_v = CRect(CPoint(point_v.x,rectTemp_v.top), CPoint(rectTemp_v.right,rectTemp_v.bottom)); m_bModified[3]=true;break;}
		case CHANGE_R: {CRect rectTemp_v = i_to_v(&m_Rect_i); m_Rect_v = CRect(CPoint(rectTemp_v.left, rectTemp_v.top), CPoint(point_v.x,rectTemp_v.bottom)); m_bModified[1]=true;break;}
		case CHANGE_LU: {CRect rectTemp_v = i_to_v(&m_Rect_i); m_Rect_v = CRect(CPoint(point_v.x, point_v.y), CPoint(rectTemp_v.right,rectTemp_v.bottom)); m_bModified[0]=true;m_bModified[3]=true;break;}
		case CHANGE_RU: {CRect rectTemp_v = i_to_v(&m_Rect_i); m_Rect_v = CRect(CPoint(rectTemp_v.left, point_v.y), CPoint(point_v.x,rectTemp_v.bottom)); m_bModified[0]=true;m_bModified[1]=true;break;}
		case CHANGE_LB: {CRect rectTemp_v = i_to_v(&m_Rect_i); m_Rect_v = CRect(CPoint(point_v.x, rectTemp_v.top), CPoint(rectTemp_v.right,point_v.y)); m_bModified[2]=true;m_bModified[3]=true;break;}
		case CHANGE_RB: {CRect rectTemp_v = i_to_v(&m_Rect_i); m_Rect_v = CRect(CPoint(rectTemp_v.left, rectTemp_v.top), CPoint(point_v.x,point_v.y)); m_bModified[2]=true;m_bModified[1]=true;break;}
		default :
			{
				m_Rect_v = CRect(m_PointStart_v, point_v);
			}
		}
		m_Rect_v.NormalizeRect();
		wnd->Invalidate();
		return;
	} 
	MOUSE_MODE enumMouseMode = CheckRect(&point_v, &m_Rect_i);
	if(enumMouseMode != CHANGE_NONE){m_enumMouseMode = enumMouseMode; wnd->Invalidate(); return;}
	m_enumMouseMode = enumMouseMode;
	/*
	enumMouseMode = CheckLine(&point_v, &m_HBar1_i);
	if(enumMouseMode != CHANGE_NONE){m_enumMouseMode = (MOUSE_MODE)(CHANGE_LINE_OFFSET + enumMouseMode); wnd->Invalidate(); return;}
	enumMouseMode = CheckLine(&point_v, &m_HBar2_i);
	if(enumMouseMode != CHANGE_NONE){m_enumMouseMode = (MOUSE_MODE)(CHANGE_LINE_OFFSET + CHANGE_LINE_OFFSET + enumMouseMode); wnd->Invalidate(); return;}
	enumMouseMode = CheckLine(&point_v, &m_VBar1_i);
	if(enumMouseMode != CHANGE_NONE){m_enumMouseMode = (MOUSE_MODE)(CHANGE_LINE_OFFSET + CHANGE_LINE_OFFSET + CHANGE_LINE_OFFSET + enumMouseMode); wnd->Invalidate(); return;}
	enumMouseMode = CheckLine(&point_v, &m_VBar2_i);
	if(enumMouseMode != CHANGE_NONE){m_enumMouseMode = (MOUSE_MODE)(CHANGE_LINE_OFFSET + CHANGE_LINE_OFFSET + CHANGE_LINE_OFFSET + CHANGE_LINE_OFFSET + enumMouseMode); wnd->Invalidate(); return;}
	*/

	wnd->Invalidate(); 
}
/*
void ViewDraw::ZoomReset( const PanImage* panImg,  CWnd* wnd)
{
	m_dScale = 1;
	CRect rectClient;
	wnd->GetClientRect(&rectClient);

	int iHeight_v = GetClientHeight(wnd);
	int iWidth_v = GetClientWidth(wnd);

	int iBarWidth = ::GetSystemMetrics(SM_CYHSCROLL);
	int iBarHeight = ::GetSystemMetrics(SM_CXVSCROLL);
	const CImage* cimg=panImg->GetCurrentProcess();
	int iWidth_i = max(0,cimg->GetWidth());
	int iHeight_i = max(0,cimg->GetHeight());

	int iWidth_tv = (int)(iWidth_i*m_dScale);
	int iHeight_tv = (int)(iHeight_i*m_dScale);

	SCROLLINFO si = { 0 };

	wnd->GetScrollInfo(SB_VERT, &si);
	if(si.nPage == 0){m_bRBar = false;}

	wnd->GetScrollInfo(SB_HORZ, &si);
	if(si.nPage == 0){m_bCBar = false;}

	int iHeightIfNoBar_v = iHeight_v+(m_bCBar ? iBarHeight : 0);
	int iWidthIfNoBar_v = iWidth_v+(m_bRBar ? iBarWidth : 0);

	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->AdjustViewClientSize(cimg->GetWidth(), cimg->GetHeight(),iWidthIfNoBar_v, iHeightIfNoBar_v);
	SetScroll(panImg, wnd);

	SetDispOriginC_tv(0);
	SetDispOriginR_tv(0);

	wnd->GetScrollInfo(SB_HORZ, &si);
	if(si.nPage>0)
	{
		si.nPos = 0; 
		wnd->SetScrollInfo(SB_HORZ, &si, TRUE);
	}

	wnd->GetScrollInfo(SB_VERT, &si);
	if(si.nPage>0)
	{
		si.nPos = 0; 
		wnd->SetScrollInfo(SB_VERT, &si, TRUE);
	}
}
*/

void ViewDraw::OnDraw(CWnd* wnd, CDC* pDC, const PanImage* panImg)
{

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);

	CImage imgZoomed;
	int iHeight_v = GetClientHeight(wnd);
	int iWidth_v = GetClientWidth(wnd);

	CBitmap bufferBmp; 
	bufferBmp.CreateCompatibleBitmap(pDC, iWidth_v, iHeight_v);
	CBitmap* pOldBmp = memDC.SelectObject(&bufferBmp);

	double dDispOriginR_tv = GetDispOriginR_tv();
	double dDispOriginC_tv = GetDispOriginC_tv();



	double dR0_i = (dDispOriginR_tv/m_dScale);
	double dC0_i = (dDispOriginC_tv/m_dScale);
	const CImage* img=panImg->GetCurrentProcess();
	if (img->IsNull()){return;}

	int iRMax = img->GetHeight()-1;
	int iCMax = img->GetWidth()-1;


	ZoomImage(img,&imgZoomed,dR0_i,dC0_i,m_dScale,iWidth_v,iHeight_v,m_bRGB_Separate, m_byBG_R, m_byBG_G, m_byBG_B, m_bCentered);
	CImage imgValue;
	ZoomImage(img,&imgValue,dR0_i,dC0_i,m_dScale,iWidth_v,iHeight_v,false, m_byBG_R, m_byBG_G, m_byBG_B, m_bCentered);

	int iGrid = 0;
	switch(m_iGrid)
	{
	case ID_TOOLBAR_GRID_NONE:{iGrid = 0;break;}
	case ID_TOOLBAR_GRID_DOT:{iGrid = 1;break;}
	case ID_TOOLBAR_GRID_LINE:{iGrid = 2;break;}
	case ID_TOOLBAR_GRID_CONNECT:{iGrid = 3;break;}
	default:{iGrid = 0;}
	}
	ImposeGrid(&imgValue, &imgZoomed, &imgZoomed, iGrid, int(dR0_i)-dR0_i, int(dC0_i)-dC0_i,m_dScale, 10, iRMax, iCMax);
	if(m_bValue == true)
	{
		ImposeRGBValue(panImg, &imgZoomed, &imgZoomed, iGrid, int(dR0_i)-dR0_i, int(dC0_i)-dC0_i,m_dScale, 10, int(dR0_i),int(dC0_i),iRMax, iCMax);
	}
	if(m_bDragging == true)
	{
		if (m_Rect_v.IsRectNull() == FALSE)
		{
			CRect rect_i = v_to_i(&m_Rect_v);
			CRect rect_v = i_to_v(&rect_i);
			ImposeRect(&imgZoomed, &imgZoomed,&rect_v);
		}
	}
	else
	{
		if (m_Rect_i.IsRectNull() == FALSE)
		{
			CRect rect_v = i_to_v(&m_Rect_i);
			ImposeRect(&imgZoomed, &imgZoomed,&rect_v);
		}
	}

	if(m_HBar1_i.bValid==true)
	{
		Line line_v; 
		line_v=i_to_v(&m_HBar1_i); 
		ImposeLine(&imgZoomed, &imgZoomed, line_v.dR0, line_v.dC0, line_v.dR1, line_v.dC1);
	}
	if(m_HBar2_i.bValid==true){Line line_v; line_v=i_to_v(&m_HBar2_i); ImposeLine(&imgZoomed, &imgZoomed, line_v.dR0, line_v.dC0, line_v.dR1, line_v.dC1);}
	if(m_VBar1_i.bValid==true){Line line_v; line_v=i_to_v(&m_VBar1_i); ImposeLine(&imgZoomed, &imgZoomed, line_v.dR0, line_v.dC0, line_v.dR1, line_v.dC1);}
	if(m_VBar2_i.bValid==true){Line line_v; line_v=i_to_v(&m_VBar2_i); ImposeLine(&imgZoomed, &imgZoomed, line_v.dR0, line_v.dC0, line_v.dR1, line_v.dC1);}


	CImage imgAlphaed;
	ImposeAlphaChannel(&imgZoomed,&imgAlphaed);

	imgAlphaed.BitBlt( memDC.GetSafeHdc(), 0, 0,imgAlphaed.GetWidth(), imgAlphaed.GetHeight(), 0, 0 );
	int ii = imgAlphaed.GetWidth();
	pDC->BitBlt(0, 0, iWidth_v, iHeight_v, &memDC, 0, 0,SRCCOPY);

	memDC.SelectObject(pOldBmp);
}


void CheckIfScrollBarsAreNeeded(const int iWidth_tv, const int iHeight_tv, const int iWidthIfNoBar_v, const int iHeightIfNoBar_v, const int iBarWidth, const int iBarHeight, bool* bRBar, bool* bCBar)
{

	if((iWidth_tv <= iWidthIfNoBar_v)&&(iHeight_tv <= iHeightIfNoBar_v))
	{
		*bRBar = false;
		*bCBar = false;
		return;
	}

	if(iWidth_tv>iWidthIfNoBar_v)
	{
		*bCBar = true;

		if(iHeight_tv <= iHeightIfNoBar_v-iBarHeight)
		{
			*bRBar = false;
			return;
		}
		*bRBar = true;
		return;
	}

	*bRBar = true;
	if(iWidth_tv <= iWidthIfNoBar_v-iBarWidth)
	{
		*bCBar = false;
		return;
	}
	*bCBar = true;
	return;

}

void ViewDraw::SetScroll(const PanImage* panImg, CWnd* wnd)
{
	int iHeight_v = GetClientHeight(wnd);
	int iWidth_v = GetClientWidth(wnd);

	int iBarWidth = ::GetSystemMetrics(SM_CYHSCROLL);
	int iBarHeight = ::GetSystemMetrics(SM_CXVSCROLL);
	const CImage* cimg=panImg->GetCurrentProcess();
	int iWidth_i = max(0,cimg->GetWidth());
	int iHeight_i = max(0,cimg->GetHeight());

	int iWidth_tv = (int)(iWidth_i*m_dScale);
	int iHeight_tv = (int)(iHeight_i*m_dScale);

	SCROLLINFO si = { 0 };
	int iPageV, iPageH;
	wnd->GetScrollInfo(SB_VERT, &si);
	if(si.nPage == 0){m_bRBar = false;}
	iPageV = si.nPage;

	wnd->GetScrollInfo(SB_HORZ, &si);
	if(si.nPage == 0){m_bCBar = false;}
	iPageH = si.nPage;

	int iHeightIfNoBar_v = iHeight_v+(m_bCBar ? iBarHeight : 0);
	int iWidthIfNoBar_v = iWidth_v+(m_bRBar ? iBarWidth : 0);

	bool bRBar = false;
	bool bCBar = false;


	CheckIfScrollBarsAreNeeded(iWidth_tv, iHeight_tv, iWidthIfNoBar_v, iHeightIfNoBar_v, iBarWidth, iBarHeight, &bRBar, &bCBar);

	if(bRBar == true)
	{
		wnd->GetScrollInfo(SB_VERT, &si);
		int iPageR = (iHeightIfNoBar_v-(bCBar ? iBarHeight:0))/10;
		si.nMin = 0;
		si.nMax = max(0,(iHeight_tv-(iHeightIfNoBar_v-(bCBar ? iBarHeight:0)))+1);
		si.nPage = min(si.nMax,iPageR);
		if(si.nPage>0){m_bRBar = true;}else{m_bRBar = false;}
		wnd->SetScrollInfo(SB_VERT, &si, TRUE);
	}
	else
	{
		SetDispOriginR_tv(0);
		si.nMin = 0;
		si.nMax = 0;
		si.nPage = 0;
		m_bRBar = false;
		wnd->SetScrollInfo(SB_VERT, &si, TRUE);
	}

	if(bCBar == true)
	{
		int iPageC = (iWidthIfNoBar_v-(bRBar ? iBarWidth :0))/10;
		wnd->GetScrollInfo(SB_HORZ, &si);
		si.nMin = 0;
		si.nMax = max(0,(iWidth_tv-(iWidthIfNoBar_v-(bRBar ? iBarWidth :0)))+1);
		si.nPage = min(si.nMax, iPageC);
		if(si.nPage>0){m_bCBar = true;}else{m_bCBar = false;}
		wnd->SetScrollInfo(SB_HORZ, &si, TRUE);
	}
	else
	{
		SetDispOriginC_tv(0);
		si.nMin = 0;
		si.nMax = 0;
		si.nPage = 0;
		m_bCBar = false;
		wnd->SetScrollInfo(SB_HORZ, &si, TRUE);
	}

}
void ViewDraw::SetGridEnableDesable()
{
	if(m_dScale>10){	m_bGridAble = true;}
	else{m_bGridAble = false;}
}



BOOL ViewDraw::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	if (nHitTest == HTCLIENT) 
	{
		switch(m_enumMouseMode)
		{
		case CHANGE_OUT_OF_REGION:{return FALSE;}
		case CHANGE_NONE:{SetCursor(AfxGetApp()->LoadCursorW(IDC_CURSOR_CROSS));return TRUE;}
		case CHANGE_L:{SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZEWE));return TRUE;}
		case CHANGE_R:{SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZEWE));return TRUE;}
		case CHANGE_U:{SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZENS));return TRUE;}
		case CHANGE_B:{SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZENS));return TRUE;}
		case CHANGE_LU:{SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZENWSE));return TRUE;}
		case CHANGE_RB:{SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZENWSE));return TRUE;}
		case CHANGE_RU:{SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZENESW));return TRUE;}
		case CHANGE_LB:{SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZENESW));return TRUE;}
		case CHANGE_ZOOMUP:{SetCursor(AfxGetApp()->LoadCursorW(IDC_CURSOR_ZOOMIN));return TRUE;}
		case CHANGE_LINE1_LR:{}
		case CHANGE_LINE1_UD:{}
		case CHANGE_LINE1_1ST:{}
		case CHANGE_LINE1_2ND:{}
		}
	}
	AfxGetApp()->LoadCursorW(IDC_ARROW);
	
	return FALSE;
}