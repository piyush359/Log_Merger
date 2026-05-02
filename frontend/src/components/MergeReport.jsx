function Stat({ label, value, color }) {
  return (
    <div style={{
      background: 'var(--gray-l)', borderRadius: 'var(--radius-sm)',
      padding: '10px 14px', marginBottom: 8
    }}>
      <div style={{ fontSize: 12, color: 'var(--gray)', marginBottom: 2 }}>{label}</div>
      <div style={{ fontWeight: 600, fontSize: 17, color: color || '#1a1a18' }}>{value}</div>
    </div>
  )
}

export default function MergeReport({ merge, files }) {
  return (
    <div style={{
      background: 'var(--card)', border: '1px solid var(--border)',
      borderRadius: 'var(--radius)', padding: 20
    }}>
      <h2 style={{ fontSize: 16, fontWeight: 600, marginBottom: 14 }}>Merge cost report</h2>
      <Stat label="Files processed" value={files.length} />
      <Stat label="Naïve merge cost"   value={`${merge.naive_cost.toLocaleString()} B`} color="var(--amber)" />
      <Stat label="Optimal merge cost" value={`${merge.optimal_cost.toLocaleString()} B`} color="var(--teal)" />
      <Stat label="Bytes saved"        value={`${merge.saved.toLocaleString()} B (${merge.saved_pct.toFixed(1)}%)`} color="var(--teal)" />

      <div style={{ marginTop: 14 }}>
        <div style={{ fontSize: 13, fontWeight: 500, marginBottom: 8 }}>Merge steps (optimal order)</div>
        {merge.steps.map((s, i) => (
          <div key={i} style={{
            fontSize: 12, padding: '7px 10px', marginBottom: 5,
            background: 'var(--blue-l)', borderRadius: 6,
            color: 'var(--blue)', lineHeight: 1.5
          }}>
            <b>{i + 1}.</b> {s.a} ({s.a_cost.toLocaleString()}B)
            &nbsp;+&nbsp;{s.b} ({s.b_cost.toLocaleString()}B)
            &nbsp;→&nbsp;<b>{s.merged_cost.toLocaleString()}B</b>
          </div>
        ))}
      </div>
    </div>
  )
}
