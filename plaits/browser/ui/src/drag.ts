// Vertical drag shared by knobs and matrix cells.
//
// Travel is measured from where the drag started (not accumulated from the
// current value), so every control covers its whole range over the same
// distance. Listeners live on window for the length of the gesture, so a
// release anywhere (over another control, outside the editor, or after the
// element lost pointer capture or re-rendered) always ends it.

/** Pixels of vertical travel for a control's full range. */
export const FULL_RANGE_PX = 200
/** Shift-drag is this many times finer. */
export const FINE = 10

export function startVerticalDrag(
  event: PointerEvent,
  onMove: (travel: number) => void,
  onEnd?: () => void,
): void {
  if (event.button !== 0) return
  event.preventDefault()
  const target = event.currentTarget as Element | null
  try {
    // Keeps the drag cursor while the pointer is over other elements.
    target?.setPointerCapture(event.pointerId)
  } catch { /* capture is a nicety; window listeners do the work */ }
  let last = event.clientY
  let travel = 0  // fraction of the full range
  const move = (e: PointerEvent) => {
    if (e.pointerId !== event.pointerId) return
    const dy = last - e.clientY
    last = e.clientY
    travel += (e.shiftKey ? dy / FINE : dy) / FULL_RANGE_PX
    onMove(travel)
  }
  const end = (e?: Event) => {
    if (e instanceof PointerEvent && e.pointerId !== event.pointerId) return
    window.removeEventListener('pointermove', move, true)
    window.removeEventListener('pointerup', end, true)
    window.removeEventListener('pointercancel', end, true)
    window.removeEventListener('blur', end)
    try {
      if (target?.hasPointerCapture(event.pointerId)) target.releasePointerCapture(event.pointerId)
    } catch { /* already released */ }
    onEnd?.()
  }
  window.addEventListener('pointermove', move, true)
  window.addEventListener('pointerup', end, true)
  window.addEventListener('pointercancel', end, true)
  window.addEventListener('blur', end)
}
