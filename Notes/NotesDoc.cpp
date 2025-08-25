#include <afx.h>
#include <afxdlgs.h>

// NotesDoc.cpp: implementación de la clase CNotesDoc
//

#include "pch.h"
#include "framework.h"
// Se pueden definir SHARED_HANDLERS en un proyecto ATL implementando controladores de vista previa, miniatura
// y filtro de búsqueda, y permiten compartir código de documentos con ese proyecto.
#ifndef SHARED_HANDLERS
#include "Notes.h"
#endif

#include "NotesDoc.h"

#include <propkey.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CNotesDoc

IMPLEMENT_DYNCREATE(CNotesDoc, CDocument)

BEGIN_MESSAGE_MAP(CNotesDoc, CDocument)
END_MESSAGE_MAP()


// Construcción o destrucción de CNotesDoc

CNotesDoc::CNotesDoc() noexcept
{
	// TODO: agregar aquí el código de construcción único

}

CNotesDoc::~CNotesDoc()
{
}

BOOL CNotesDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	if (!m_viewList.IsEmpty())
	{
		reinterpret_cast<CEditView*>(m_viewList.GetHead())->SetWindowText(nullptr);
	}

	// TODO: agregar aquí código de reinicio
	// (los documentos SDI volverán a utilizar este documento)

	return TRUE;
}




// Serialización de CNotesDoc

void CNotesDoc::Serialize(CArchive& ar)
{
	// CEditView contiene un control de edición que controla toda la serialización
	if (!m_viewList.IsEmpty())
	{
		reinterpret_cast<CEditView*>(m_viewList.GetHead())->SerializeRaw(ar);
	}
#ifdef SHARED_HANDLERS

	if (m_viewList.IsEmpty() && ar.IsLoading())
	{
		CFile* pFile = ar.GetFile();
		pFile->Seek(0, FILE_BEGIN);
		ULONGLONG nFileSizeBytes = pFile->GetLength();
		ULONGLONG nFileSizeChars = nFileSizeBytes/sizeof(TCHAR);
		LPTSTR lpszText = (LPTSTR)malloc(((size_t)nFileSizeChars + 1) * sizeof(TCHAR));
		if (lpszText != nullptr)
		{
			ar.Read(lpszText, (UINT)nFileSizeBytes);
			lpszText[nFileSizeChars] = '\0';
			m_strThumbnailContent = lpszText;
			m_strSearchContent = lpszText;
		}
	}
#endif
}

#ifdef SHARED_HANDLERS

// Compatibilidad con miniaturas
void CNotesDoc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// Modifique este código para dibujar los datos del documento
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(m_strThumbnailContent, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// Compatibilidad con controladores de búsqueda
void CNotesDoc::InitializeSearchContent()
{
	// Establezca contenido de búsqueda a partir de los datos del documento.
	// Las partes de contenido deben ir separadas por ";"

	// Usar todo el contenido del archivo de texto como contenido de búsqueda.
	SetSearchContent(m_strSearchContent);
}

void CNotesDoc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = nullptr;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != nullptr)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// Diagnósticos de CNotesDoc

#ifdef _DEBUG
void CNotesDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CNotesDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG
BOOL CNotesDoc::DoSave(LPCTSTR lpszPathName, BOOL bReplace)
{
	CString strFilter = _T("Archivo de texto (*.txt)|*.txt||");
	CFileDialog dlg(FALSE, _T("txt"), NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		strFilter);

	// Mostrar siempre el diálogo "Guardar como"
	if (dlg.DoModal() != IDOK)
		return FALSE;

	CString path = dlg.GetPathName();

	// Si no tiene extensión, agregamos .txt
	if (path.Right(4).CompareNoCase(_T(".txt")) != 0)
		path += _T(".txt");

	return OnSaveDocument(path);
}
BOOL CNotesDoc::OnSaveDocument(LPCTSTR lpszPathName)
{
	// Guardar el contenido del CEditView en texto plano
	if (!m_viewList.IsEmpty())
	{
		CStdioFile file;
		if (!file.Open(lpszPathName, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
			return FALSE;

		CString text;
		reinterpret_cast<CEditView*>(m_viewList.GetHead())->GetEditCtrl().GetWindowText(text);
		file.WriteString(text);

		file.Close();
		return TRUE;
	}
	return FALSE;
}
// Comandos de CNotesDoc
