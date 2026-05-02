import { BarChart, Bar, XAxis, YAxis, Tooltip, ResponsiveContainer, Cell } from 'recharts'

export default function SavingsChart({ merge, huffman }) {
  const mergeData = [
    { name: 'Naïve merge',   value: merge.naive_cost,   fill: '#F0997B' },
    { name: 'Optimal merge', value: merge.optimal_cost, fill: '#1D9E75' },
  ]
  const huffData = [
    { name: 'Fixed 8-bit', value: huffman.original_bits, fill: '#F0997B' },
    { name: 'Huffman',     value: huffman.huffman_bits,  fill: '#1D9E75' },
  ]

  const Card = ({ title, pct, data, unit }) => (
    <div style={{
      background: 'var(--card)', border: '1px solid var(--border)',
      borderRadius: 'var(--radius)', padding: 20, flex: 1
    }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start', marginBottom: 14 }}>
        <div style={{ fontWeight: 600, fontSize: 15 }}>{title}</div>
        <div style={{
          background: 'var(--teal-l)', color: 'var(--teal)',
          fontWeight: 700, fontSize: 18, padding: '2px 10px',
          borderRadius: 8
        }}>{pct.toFixed(1)}% saved</div>
      </div>
      <ResponsiveContainer width="100%" height={120}>
        <BarChart data={data} barCategoryGap="30%">
          <XAxis dataKey="name" tick={{ fontSize: 12 }} axisLine={false} tickLine={false} />
          <YAxis hide />
          <Tooltip
            formatter={v => [`${v.toLocaleString()} ${unit}`, '']}
            contentStyle={{ borderRadius: 8, fontSize: 13, border: '1px solid var(--border)' }}
          />
          <Bar dataKey="value" radius={[6,6,0,0]}>
            {data.map((entry, i) => <Cell key={i} fill={entry.fill} />)}
          </Bar>
        </BarChart>
      </ResponsiveContainer>
    </div>
  )

  return (
    <div style={{ display: 'flex', gap: 16 }}>
      <Card title="Merge cost comparison"  pct={merge.saved_pct}   data={mergeData} unit="B" />
      <Card title="Compression comparison" pct={huffman.saved_pct} data={huffData}  unit="bits" />
    </div>
  )
}
