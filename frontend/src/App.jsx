import { useState } from 'react'
import FileUpload from './components/FileUpload.jsx'
import MergeReport from './components/MergeReport.jsx'
import HuffmanReport from './components/HuffmanReport.jsx'
import MergeTree from './components/MergeTree.jsx'
import SavingsChart from './components/SavingsChart.jsx'

export default function App() {
  const [result, setResult] = useState(null)
  const [loading, setLoading] = useState(false)
  const [error, setError]   = useState(null)

  async function handleAnalyze(files) {
    setLoading(true)
    setError(null)
    setResult(null)
    try {
      const fd = new FormData()
      files.forEach(f => fd.append('files', f))
      const res = await fetch('/api/analyze', { method: 'POST', body: fd })
      const data = await res.json()
      if (!res.ok) throw new Error(data.error || 'Server error')
      setResult(data)
    } catch (e) {
      setError(e.message)
    } finally {
      setLoading(false)
    }
  }

  return (
    <div style={{ maxWidth: 960, margin: '0 auto', padding: '32px 20px' }}>
      {/* Header */}
      <div style={{ marginBottom: 32 }}>
        <h1 style={{ fontSize: 26, fontWeight: 600, color: '#1a1a18', marginBottom: 6 }}>
          Log Merger &amp; Compression
        </h1>
        <p style={{ color: 'var(--gray)', fontSize: 15 }}>
          Upload 2+ sorted log files — optimal merge pattern + Huffman coding, with cost savings report.
        </p>
      </div>

      {/* Upload */}
      <FileUpload onAnalyze={handleAnalyze} loading={loading} />

      {/* Error */}
      {error && (
        <div style={{
          marginTop: 20, padding: '14px 18px',
          background: 'var(--red-l)', border: '1px solid var(--red)',
          borderRadius: 'var(--radius-sm)', color: 'var(--red)', fontSize: 14
        }}>
          {error}
        </div>
      )}

      {/* Loading */}
      {loading && (
        <div style={{ marginTop: 40, textAlign: 'center', color: 'var(--gray)' }}>
          <div style={{ fontSize: 15, marginBottom: 8 }}>Analyzing files...</div>
          <progress style={{ width: 200 }} />
        </div>
      )}

      {/* Results */}
      {result && !loading && (
        <div style={{ marginTop: 32 }}>
          <SavingsChart merge={result.merge} huffman={result.huffman} />
          <div style={{ display: 'grid', gridTemplateColumns: '1fr 1fr', gap: 16, marginTop: 16 }}>
            <MergeReport merge={result.merge} files={result.files} />
            <HuffmanReport huffman={result.huffman} />
          </div>
          <MergeTree tree={result.merge.tree} steps={result.merge.steps} />
        </div>
      )}
    </div>
  )
}
