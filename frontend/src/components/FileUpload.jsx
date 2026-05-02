import { useState, useRef } from 'react'

export default function FileUpload({ onAnalyze, loading }) {
  const [files, setFiles] = useState([])
  const [dragging, setDragging] = useState(false)
  const inputRef = useRef()

  function addFiles(incoming) {
    const arr = Array.from(incoming)
    setFiles(prev => {
      const names = new Set(prev.map(f => f.name))
      return [...prev, ...arr.filter(f => !names.has(f.name))]
    })
  }

  function removeFile(name) {
    setFiles(prev => prev.filter(f => f.name !== name))
  }

  function onDrop(e) {
    e.preventDefault(); setDragging(false)
    addFiles(e.dataTransfer.files)
  }

  const canSubmit = files.length >= 2 && !loading

  return (
    <div style={{
      background: 'var(--card)', border: '1px solid var(--border)',
      borderRadius: 'var(--radius)', padding: 24
    }}>
      {/* Drop zone */}
      <div
        onClick={() => inputRef.current.click()}
        onDragOver={e => { e.preventDefault(); setDragging(true) }}
        onDragLeave={() => setDragging(false)}
        onDrop={onDrop}
        style={{
          border: `2px dashed ${dragging ? 'var(--blue)' : 'var(--border)'}`,
          borderRadius: 'var(--radius-sm)', padding: '28px 20px',
          textAlign: 'center', cursor: 'pointer',
          background: dragging ? 'var(--blue-l)' : 'var(--gray-l)',
          transition: 'all .15s'
        }}
      >
        <div style={{ fontSize: 32, marginBottom: 8 }}>📂</div>
        <div style={{ fontWeight: 500, marginBottom: 4 }}>Drop log files here</div>
        <div style={{ fontSize: 13, color: 'var(--gray)' }}>or click to browse — need at least 2</div>
      </div>
      <input
        ref={inputRef} type="file" multiple accept=".log,.txt"
        style={{ display: 'none' }}
        onChange={e => addFiles(e.target.files)}
      />

      {/* File list */}
      {files.length > 0 && (
        <div style={{ marginTop: 16 }}>
          {files.map(f => (
            <div key={f.name} style={{
              display: 'flex', alignItems: 'center', justifyContent: 'space-between',
              padding: '8px 12px', marginBottom: 6,
              background: 'var(--teal-l)', borderRadius: 'var(--radius-sm)',
              fontSize: 14
            }}>
              <span style={{ fontWeight: 500, color: 'var(--teal)' }}>{f.name}</span>
              <div style={{ display: 'flex', alignItems: 'center', gap: 12 }}>
                <span style={{ color: 'var(--gray)', fontSize: 12 }}>
                  {(f.size / 1024).toFixed(1)} KB
                </span>
                <button onClick={() => removeFile(f.name)} style={{
                  border: 'none', background: 'none', cursor: 'pointer',
                  color: 'var(--gray)', fontSize: 16, lineHeight: 1
                }}>×</button>
              </div>
            </div>
          ))}
        </div>
      )}

      {/* Analyze button */}
      <button
        onClick={() => onAnalyze(files)}
        disabled={!canSubmit}
        style={{
          marginTop: 16, width: '100%', padding: '12px 0',
          background: canSubmit ? 'var(--blue)' : '#ccc',
          color: '#fff', border: 'none', borderRadius: 'var(--radius-sm)',
          fontWeight: 600, fontSize: 15, cursor: canSubmit ? 'pointer' : 'default',
          transition: 'background .15s'
        }}
      >
        {loading ? 'Analyzing...' : `Analyze ${files.length} file${files.length !== 1 ? 's' : ''}`}
      </button>
    </div>
  )
}
