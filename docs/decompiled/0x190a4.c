// sub_190A4 @ 0x190a4 size 0xa0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_190A4(int a1, int a2, int a3, unsigned int a4, int a5)
{
  __m64 v5; // mm1
  __m64 v6; // mm0
  int v7; // esi
  int v8; // edi
  int v9; // ecx
  __m64 v10; // mm1
  __m64 v11; // mm2
  __m64 v12; // mm3
  int i; // ebx
  __m64 v14; // mm2
  __m64 v15; // mm3

  sub_27F76(1);
  v5 = _mm_cvtsi32_si64(8 * ((a5 << 16) | a4));
  v6 = _m_por(_m_psllqi(v5, 0x20u), v5);
  v7 = a1 + 4 * a3;
  v8 = a2 + 4 * a3;
  v9 = -a3;
  v10.m64_u64 = 0;
  do
  {
    v11 = _m_pmulhw(*(__m64 *)(v7 + 4 * v9), v6);
    v12 = _m_pmulhw(*(__m64 *)(v7 + 4 * v9 + 8), v6);
    for ( i = 3; i != 0; --i )
    {
      v11 = _m_paddsw(v11, v11);
      v12 = _m_paddsw(v12, v12);
    }
    v14 = _m_paddsw(v11, *(__m64 *)(v8 + 4 * v9));
    v15 = _m_paddsw(v12, *(__m64 *)(v8 + 4 * v9 + 8));
    *(__m64 *)(v8 + 4 * v9) = v14;
    *(__m64 *)(v8 + 4 * v9 + 8) = v15;
    v10 = _m_por(_m_por(v10, v14), v15);
    v9 += 4;
  }
  while ( v9 != 0 );
  _m_empty();
  sub_27F76(0);
  return _mm_cvtsi64_si32(_m_packuswb(v10, v10)) == 0;
}

