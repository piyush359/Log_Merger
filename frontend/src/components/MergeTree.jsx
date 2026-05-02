import { useState } from 'react'

// Recursively layout nodes into x,y positions
function layoutTree(node, depth = 0, xMin = 0, xMax = 1) {
  if (!node) return []
  const x = (xMin + xMax) / 2
  const y = depth
  const nodes = [{ ...node, x, y, id: `${node.label}-${depth}` }]
  if (node.left)  nodes.push(...layoutTree(node.left,  depth+1, xMin, x))
  if (node.right) nodes.push(...layoutTree(node.right, depth+1, x, xMax))
  return nodes
}

function getEdges(node, depth = 0, xMin = 0, xMax = 1) {
  if (!node) return []
  const px = (xMin + xMax) / 2, py = depth
  const edges = []
  if (node.left) {
    const cx = (xMin + (xMin+xMax)/2) / 2
    edges.push({ x1: px, y1: py, x2: cx, y2: depth+1 })
    edges.push(...getEdges(node.left, depth+1, xMin, (xMin+xMax)/2))
  }
  if (node.right) {
    const cx = ((xMin+xMax)/2 + xMax) / 2
    edges.push({ x1: px, y1: py, x2: cx, y2: depth+1 })
    edges.push(...getEdges(node.right, depth+1, (xMin+xMax)/2, xMax))
  }
  return edges
}

function treeDepth(node) {
  if (!node) return 0
  return 1 + Math.max(treeDepth(node.left), treeDepth(node.right))
}

export default function MergeTree({ tree, steps }) {
  const [activeStep, setActiveStep] = useState(-1)

  if (!tree) return null

  const W = 680, PAD = 40
  const depth = treeDepth(tree)
  const H = Math.max(180, depth * 70 + PAD * 2)

  const nodes = layoutTree(tree)
  const edges = getEdges(tree)

  const toX = x => PAD + x * (W - PAD * 2)
  const toY = y => PAD + y * ((H - PAD * 2) / Math.max(depth - 1, 1))

  // Which node labels are "active" up to current step
  const activeLabels = new Set()
  if (activeStep >= 0) {
    for (let i = 0; i <= activeStep && i < steps.length; i++) {
      activeLabels.add(steps[i].a)
      activeLabels.add(steps[i].b)
      activeLabels.add(`(${steps[i].a}+${steps[i].b})`)
    }
  }

  const isNew = n => activeStep >= 0 && steps[activeStep] &&
    n.label === `(${steps[activeStep].a}+${steps[activeStep].b})`

  return (
    <div style={{
      marginTop: 16, background: 'var(--card)', border: '1px solid var(--border)',
      borderRadius: 'var(--radius)', padding: 20
    }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: 14 }}>
        <h2 style={{ fontSize: 16, fontWeight: 600 }}>Merge tree</h2>
        <div style={{ display: 'flex', alignItems: 'center', gap: 8 }}>
          <button onClick={() => setActiveStep(s => Math.max(-1, s-1))}
            disabled={activeStep < 0}
            style={{ padding: '5px 12px', borderRadius: 6, border: '1px solid var(--border)',
              background: 'transparent', cursor: activeStep < 0 ? 'default' : 'pointer', fontSize: 13 }}>
            ← Prev
          </button>
          <span style={{ fontSize: 13, color: 'var(--gray)', minWidth: 80, textAlign: 'center' }}>
            {activeStep < 0 ? 'Full tree' : `Step ${activeStep+1} / ${steps.length}`}
          </span>
          <button onClick={() => setActiveStep(s => Math.min(steps.length-1, s+1))}
            disabled={activeStep >= steps.length-1}
            style={{ padding: '5px 12px', borderRadius: 6, border: '1px solid var(--border)',
              background: 'transparent', cursor: activeStep >= steps.length-1 ? 'default' : 'pointer', fontSize: 13 }}>
            Next →
          </button>
          <button onClick={() => setActiveStep(-1)}
            style={{ padding: '5px 12px', borderRadius: 6, border: '1px solid var(--border)',
              background: 'var(--gray-l)', cursor: 'pointer', fontSize: 13 }}>
            Reset
          </button>
        </div>
      </div>

      {activeStep >= 0 && activeStep < steps.length && (
        <div style={{
          fontSize: 13, marginBottom: 12, padding: '8px 12px',
          background: 'var(--teal-l)', borderRadius: 8, color: 'var(--teal)'
        }}>
          Merge <b>{steps[activeStep].a}</b> ({steps[activeStep].a_cost.toLocaleString()}B)
          &nbsp;+&nbsp;<b>{steps[activeStep].b}</b> ({steps[activeStep].b_cost.toLocaleString()}B)
          &nbsp;→ <b>{steps[activeStep].merged_cost.toLocaleString()}B</b>
        </div>
      )}

      <svg width="100%" viewBox={`0 0 ${W} ${H}`} style={{ display: 'block' }}>
        {/* Edges */}
        {edges.map((e, i) => (
          <line key={i}
            x1={toX(e.x1)} y1={toY(e.y1)}
            x2={toX(e.x2)} y2={toY(e.y2)}
            stroke="#D3D1C7" strokeWidth="1" />
        ))}
        {/* Nodes */}
        {nodes.map(n => {
          const cx = toX(n.x), cy = toY(n.y)
          const leaf = !n.left && !n.right
          const active = activeStep < 0 || activeLabels.has(n.label)
          const fresh  = isNew(n)
          const fill   = fresh ? '#E1F5EE' : leaf ? '#E6F1FB' : '#F1EFE8'
          const stroke = fresh ? '#1D9E75' : leaf ? '#185FA5' : '#B4B2A9'
          const r = 28

          // Shorten label for display
          const label = n.label.length > 12 ? '(merged)' : n.label
          return (
            <g key={n.id} opacity={active ? 1 : 0.25}>
              <circle cx={cx} cy={cy} r={r}
                fill={fill} stroke={stroke} strokeWidth={fresh ? 2 : 1} />
              <text x={cx} y={cy - 5} textAnchor="middle" dominantBaseline="central"
                fontSize="10" fontWeight="500"
                fill={fresh ? '#085041' : leaf ? '#0C447C' : '#444441'}>
                {n.cost.toLocaleString()}B
              </text>
              <text x={cx} y={cy + 10} textAnchor="middle" dominantBaseline="central"
                fontSize="9" fill={fresh ? '#0F6E56' : '#888780'}>
                {label}
              </text>
            </g>
          )
        })}
      </svg>
    </div>
  )
}
