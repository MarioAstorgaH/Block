
// NotesView.cpp: implementación de la clase CNotesView
//

#include "pch.h"
#include "framework.h"
// Se pueden definir SHARED_HANDLERS en un proyecto ATL implementando controladores de vista previa, miniatura
// y filtro de búsqueda, y permiten compartir código de documentos con ese proyecto.
#ifndef SHARED_HANDLERS
#include "Notes.h"
#endif

#include "NotesDoc.h"
#include "NotesView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CNotesView

IMPLEMENT_DYNCREATE(CNotesView, CEditView)

BEGIN_MESSAGE_MAP(CNotesView, CEditView)
	// Comandos de impresión estándar
	ON_COMMAND(ID_FILE_PRINT, &CEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CNotesView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// Construcción o destrucción de CNotesView

CNotesView::CNotesView() noexcept
{
	// TODO: agregar aquí el código de construcción

}

CNotesView::~CNotesView()
{
}

BOOL CNotesView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: modificar aquí la clase Window o los estilos cambiando
	//  CREATESTRUCT cs

	BOOL bPreCreated = CEditView::PreCreateWindow(cs);
	cs.style &= ~(ES_AUTOHSCROLL|WS_HSCROLL);	// Habilitar ajuste de líneas

	return bPreCreated;
}


// Impresión de CNotesView


void CNotesView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CNotesView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// Preparación predeterminada de CEditView
	return CEditView::OnPreparePrinting(pInfo);
}

void CNotesView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// Comenzar impresión de CEditView predeterminada
	CEditView::OnBeginPrinting(pDC, pInfo);
}

void CNotesView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// Terminar impresión de CEditView predeterminada
	CEditView::OnEndPrinting(pDC, pInfo);
}

void CNotesView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CNotesView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// Diagnósticos de CNotesView

#ifdef _DEBUG
void CNotesView::AssertValid() const
{
	CEditView::AssertValid();
}

void CNotesView::Dump(CDumpContext& dc) const
{
	CEditView::Dump(dc);
}

CNotesDoc* CNotesView::GetDocument() const // La versión de no depuración está alineada
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CNotesDoc)));
	return (CNotesDoc*)m_pDocument;
}
#endif //_DEBUG


// Controladores de mensajes de CNotesView
