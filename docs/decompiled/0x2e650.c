// sub_2E650 @ 0x2e650 size 0xdb
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl sub_2E650(__m64 *a1, int a2)
{
  __m64 *v3; // esi
  __int16 v4; // cx
  __m64 v5; // mm7
  __m64 v6; // mm6
  __m64 v7; // mm7
  __m64 v8; // mm1
  __m64 v9; // mm0
  __m64 v10; // mm7
  __m64 v11; // mm0
  __m64 v12; // mm7

  v3 = a1 + 3072;
  v4 = dword_CC844;
  while ( a2 > 0 )
  {
    v5.m64_u64 = qword_CC810;
    v6 = _m_punpcklwd(v5, v5);
    v7 = _m_punpckhwd(v5, v5);
    v8 = _m_psllwi(_m_pmulhw(v3[1], v7), 1u);
    v3->m64_u64 = (unsigned __int64)_m_psllwi(_m_pmulhw((__m64)v3->m64_u64, v6), 1u);
    v3[1].m64_u64 = (unsigned __int64)v8;
    v9 = _m_paddsw(_m_psllwi(_m_pmulhw(v7, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    v10 = _m_paddsw(_m_psllwi(_m_pmulhw(v9, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    v11 = _m_por(_m_psrlqi(v9, 0x10u), v10);
    v12 = _m_paddsw(_m_psllwi(_m_pmulhw(v10, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    qword_CC810 = (__int64)_m_por(
                             _m_psrlqi(_m_por(_m_psrlqi(v11, 0x10u), v12), 0x10u),
                             _m_paddsw(_m_psllwi(_m_pmulhw(v12, (__m64)qword_CC740), 1u), (__m64)qword_CC748));
    v3 += 2;
    a2 -= 4;
    v4 += 4;
  }
  dword_CC844 = v4 & 0x7FFC;
  _m_empty();
}

