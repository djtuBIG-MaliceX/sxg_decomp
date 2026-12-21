// sub_2F3B1 @ 0x2f3b1 size 0x5c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__m64 *__cdecl sub_2F3B1(__m64 *a1, int a2)
{
  __m64 *result; // eax
  __m64 *v3; // esi
  __m64 v5; // mm7
  __m64 v6; // mm7
  __m64 v7; // mm1
  __m64 v8; // mm2
  bool v9; // cc

  result = a1;
  v3 = a1;
  v5 = _m_psradi(_m_pmaddwd((__m64)qword_CC378, (__m64)qword_CC3B0), 9u);
  v6 = _m_packssdw(v5, v5);
  do
  {
    v7 = _m_pmullw((__m64)v3->m64_u64, v6);
    v8 = _m_pmulhw((__m64)v3->m64_u64, v6);
    v3->m64_u64 = (unsigned __int64)_m_packssdw(
                                      _m_psradi(_m_punpcklwd(v7, v8), 9u),
                                      _m_psradi(_m_punpckhwd(v7, v8), 9u));
    ++v3;
    v9 = a2 <= 2;
    a2 -= 2;
  }
  while ( !v9 );
  _m_empty();
  return result;
}

