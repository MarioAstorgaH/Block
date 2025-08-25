
// NotesView.h: interfaz de la clase CNotesView
//

#pragma once


class CNotesView : public CEditView
{
protected: // Crear sólo a partir de serialización
	CNotesView() noexcept;
	DECLARE_DYNCREATE(CNotesView)

// Atributos
public:
	CNotesDoc* GetDocument() const;

// Operaciones
public:

// Reemplazos
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementación
public:
	virtual ~CNotesView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Funciones de asignación de mensajes generadas
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // Versión de depuración en NotesView.cpp
inline CNotesDoc* CNotesView::GetDocument() const
   { return reinterpret_cast<CNotesDoc*>(m_pDocument); }
#endif

