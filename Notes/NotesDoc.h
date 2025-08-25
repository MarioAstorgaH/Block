
// NotesDoc.h: interfaz de la clase CNotesDoc
//


#pragma once


class CNotesDoc : public CDocument
{
protected: // Crear sólo a partir de serialización
	CNotesDoc() noexcept;
	DECLARE_DYNCREATE(CNotesDoc)

// Atributos
public:

// Operaciones
public:

// Reemplazos
public:

	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS
	virtual BOOL DoSave(LPCTSTR lpszPathName, BOOL bReplace = TRUE) override;
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName) override;

// Implementación
public:
	virtual ~CNotesDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Funciones de asignación de mensajes generadas
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// Función del asistente que establece contenido de búsqueda para un controlador de búsqueda
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS

#ifdef SHARED_HANDLERS
private:
	CString m_strSearchContent;
	CString m_strThumbnailContent;
#endif // SHARED_HANDLERS
};
