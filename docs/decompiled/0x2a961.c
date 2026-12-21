// sub_2A961 @ 0x2a961 size 0x12f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__m64 *__cdecl sub_2A961(unsigned int *a1, _DWORD *a2, int a3, __m64 *a4)
{
  int v5; // ebp
  __m64 m64_u64; // mm0
  __m64 v8; // mm1
  __m64 v9; // mm5
  __m64 v10; // mm6
  __m64 v11; // mm3
  __m64 v12; // mm3
  __m64 v13; // mm2
  __m64 v14; // mm3
  __m64 v15; // mm2
  __m64 v16; // mm3
  __m64 v17; // mm2

  v5 = a3 >> 2;
  m64_u64 = (__m64)a4->m64_u64;
  v8 = a4[1];
  v9 = *(__m64 *)&dword_40080[2];
  v10 = *(__m64 *)&dword_40080[4];
  do
  {
    a2[3] = _mm_cvtsi64_si32(_m_por(_m_pand(m64_u64, (__m64)0xFFFF0000FFFFLL), _m_psllqi(_m_pand(v8, (__m64)0xFFFF0000FFFFLL), 0x10u)));
    v11 = _mm_cvtsi32_si64(*a1);
    m64_u64 = _m_por(_m_psllqi(m64_u64, 0x10u), _m_pand(v11, (__m64)0xFFFF0000FFFFLL));
    v8 = _m_por(_m_psllqi(v8, 0x10u), _m_psrlqi(v11, 0x10u));
    v12 = _m_packssdw(
            _m_psradi(_m_pmaddwd(m64_u64, (__m64)0xF90069002300FB00uLL), 0xFu),
            _m_psradi(_m_pmaddwd(v8, (__m64)0xF90069002300FB00uLL), 0xFu));
    v13 = _m_pand(_m_paddsw(v12, _m_psrlqi(v12, 0x10u)), (__m64)0xFFFF0000FFFFLL);
    *a2 = _mm_cvtsi64_si32(_m_por(v13, _m_psrlqi(v13, 0x10u)));
    v14 = _m_packssdw(_m_psradi(_m_pmaddwd(m64_u64, v9), 0xFu), _m_psradi(_m_pmaddwd(v8, v9), 0xFu));
    v15 = _m_pand(_m_paddsw(v14, _m_psrlqi(v14, 0x10u)), (__m64)0xFFFF0000FFFFLL);
    a2[1] = _mm_cvtsi64_si32(_m_por(v15, _m_psrlqi(v15, 0x10u)));
    v16 = _m_packssdw(_m_psradi(_m_pmaddwd(m64_u64, v10), 0xFu), _m_psradi(_m_pmaddwd(v8, v10), 0xFu));
    v17 = _m_pand(_m_paddsw(v16, _m_psrlqi(v16, 0x10u)), (__m64)0xFFFF0000FFFFLL);
    a2[2] = _mm_cvtsi64_si32(_m_por(v17, _m_psrlqi(v17, 0x10u)));
    ++a1;
    a2 += 4;
    --v5;
  }
  while ( v5 != 0 );
  a4->m64_u64 = (unsigned __int64)m64_u64;
  a4[1].m64_u64 = (unsigned __int64)v8;
  _m_empty();
  return a4;
}

