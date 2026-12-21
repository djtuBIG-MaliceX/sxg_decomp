// sub_2F40D @ 0x2f40d size 0x5c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__m64 *__cdecl sub_2F40D(__m64 *a1, int a2)
{
  __m64 *result; // eax
  __m64 *v3; // esi
  __m64 v5; // mm7
  __m64 v6; // mm1
  __m64 v7; // mm2
  bool v8; // cc

  if ( (dword_CBBA4 & 1) == 0 )
  {
    result = a1;
    v3 = a1 + 1024;
    v5.m64_u64 = qword_CC380;
    do
    {
      v6 = _m_pmullw((__m64)v3->m64_u64, v5);
      v7 = _m_pmulhw((__m64)v3->m64_u64, v5);
      v3->m64_u64 = (unsigned __int64)_m_packssdw(
                                        _m_psradi(_m_punpcklwd(v6, v7), 9u),
                                        _m_psradi(_m_punpckhwd(v6, v7), 9u));
      ++v3;
      v8 = a2 <= 2;
      a2 -= 2;
    }
    while ( !v8 );
    _m_empty();
  }
  return result;
}

