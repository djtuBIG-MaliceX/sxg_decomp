// sub_2A8A5 @ 0x2a8a5 size 0xbc
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__m64 *__cdecl sub_2A8A5(unsigned int *a1, _DWORD *a2, int a3, __m64 *a4)
{
  int v5; // ebp
  __m64 m64_u64; // mm0
  __m64 v8; // mm1
  __m64 v9; // mm5
  __m64 v10; // mm3
  __m64 v11; // mm3
  __m64 v12; // mm2

  v5 = a3 >> 1;
  m64_u64 = (__m64)a4->m64_u64;
  v8 = a4[1];
  v9 = *(__m64 *)&dword_40080[2];
  do
  {
    a2[1] = _mm_cvtsi64_si32(_m_por(_m_pand(m64_u64, (__m64)0xFFFF0000FFFFLL), _m_psllqi(_m_pand(v8, (__m64)0xFFFF0000FFFFLL), 0x10u)));
    v10 = _mm_cvtsi32_si64(*a1);
    m64_u64 = _m_por(_m_psllqi(m64_u64, 0x10u), _m_pand(v10, (__m64)0xFFFF0000FFFFLL));
    v8 = _m_por(_m_psllqi(v8, 0x10u), _m_psrlqi(v10, 0x10u));
    v11 = _m_packssdw(_m_psradi(_m_pmaddwd(m64_u64, v9), 0xFu), _m_psradi(_m_pmaddwd(v8, v9), 0xFu));
    v12 = _m_pand(_m_paddsw(v11, _m_psrlqi(v11, 0x10u)), (__m64)0xFFFF0000FFFFLL);
    *a2 = _mm_cvtsi64_si32(_m_por(v12, _m_psrlqi(v12, 0x10u)));
    ++a1;
    a2 += 2;
    --v5;
  }
  while ( v5 != 0 );
  a4->m64_u64 = (unsigned __int64)m64_u64;
  a4[1].m64_u64 = (unsigned __int64)v8;
  _m_empty();
  return a4;
}

