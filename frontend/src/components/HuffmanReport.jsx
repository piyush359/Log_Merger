export default function HuffmanReport({ huffman }) {
  const maxBits = Math.max(...huffman.codes.map(c => c.bits))

  return (
    <div style={{
      background: 'var(--card)', border: '1px solid var(--border)',
      borderRadius: 'var(--radius)', padding: 20
    }}>
      <h2 style={{ fontSize: 16, fontWeight: 600, marginBottom: 14 }}>Huffman compression</h2>
      <div style={{ display: 'grid', gridTemplateColumns: '1fr 1fr', gap: 8, marginBottom: 16 }}>
        {[
          { l: 'Original size',   v: `${(huffman.original_bits/8).toLocaleString()} B`, c: 'var(--amber)' },
          { l: 'Compressed size', v: `${(huffman.huffman_bits/8).toLocaleString()} B`,  c: 'var(--teal)'  },
          { l: 'Bits saved',      v: `${huffman.saved_bits.toLocaleString()}`,          c: 'var(--teal)'  },
          { l: 'Space saved',     v: `${huffman.saved_pct.toFixed(1)}%`,               c: 'var(--teal)'  },
        ].map(({ l, v, c }) => (
          <div key={l} style={{ background: 'var(--gray-l)', borderRadius: 8, padding: '10px 12px' }}>
            <div style={{ fontSize: 11, color: 'var(--gray)', marginBottom: 2 }}>{l}</div>
            <div style={{ fontWeight: 600, fontSize: 15, color: c }}>{v}</div>
          </div>
        ))}
      </div>

      <div style={{ fontSize: 13, fontWeight: 500, marginBottom: 8 }}>Code table (top 20)</div>
      <div style={{ maxHeight: 260, overflowY: 'auto' }}>
        {huffman.codes.map(({ symbol, display, code, bits }) => (
          <div key={symbol} style={{
            display: 'flex', alignItems: 'center', gap: 8,
            padding: '5px 0', borderBottom: '1px solid var(--border)', fontSize: 13
          }}>
            <span style={{
              fontFamily: 'monospace', fontSize: 12,
              background: 'var(--gray-l)', padding: '1px 6px', borderRadius: 4, minWidth: 28,
              textAlign: 'center', color: 'var(--gray)'
            }}>{display === '?' ? `\\x${symbol.toString(16).padStart(2,'0')}` : display}</span>
            <div style={{ flex: 1, height: 8, background: 'var(--gray-l)', borderRadius: 4, overflow: 'hidden' }}>
              <div style={{
                height: '100%', borderRadius: 4,
                width: `${(bits / maxBits) * 100}%`,
                background: bits <= 4 ? 'var(--teal)' : bits <= 7 ? 'var(--blue)' : 'var(--amber)'
              }}/>
            </div>
            <span style={{ fontFamily: 'monospace', fontSize: 11, color: 'var(--blue)', minWidth: 60 }}>{code}</span>
            <span style={{ fontSize: 11, color: 'var(--gray)', minWidth: 40, textAlign: 'right' }}>{bits}b</span>
          </div>
        ))}
      </div>
    </div>
  )
}
