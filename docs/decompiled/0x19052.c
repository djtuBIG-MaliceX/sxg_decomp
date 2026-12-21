// sub_19052 @ 0x19052 size 0x52
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_19052(int a1, int a2, int a3)
{
  int v3; // esi
  int v4; // edi
  int v5; // ecx
  __m64 v6; // mm3

  sub_27F76(1);
  v3 = a1 + 4 * a3;
  v4 = a2 + 4 * a3;
  v5 = -a3;
  do
  {
    v6 = _m_paddsw(*(__m64 *)(v3 + 4 * v5 + 8), *(__m64 *)(v4 + 4 * v5 + 8));
    *(__m64 *)(v4 + 4 * v5) = _m_paddsw(*(__m64 *)(v3 + 4 * v5), *(__m64 *)(v4 + 4 * v5));
    *(__m64 *)(v4 + 4 * v5 + 8) = v6;
    v5 += 4;
  }
  while ( v5 != 0 );
  _m_empty();
  return sub_27F76(0);
}

