// sub_2F78A @ 0x2f78a size 0x1df
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl __spoils<ecx> sub_2F78A(__m64 *a1, int a2)
{
  __m64 *v2; // esi
  int v3; // ecx
  int v4; // eax
  __m64 v5; // mm0
  bool v6; // cc
  __m64 *v7; // esi
  int v8; // ecx
  int v9; // eax
  __m64 v10; // mm0
  __m64 *v11; // esi
  __m64 *v12; // edi
  int v13; // ecx
  __m64 v14; // mm7
  __m64 v15; // mm1
  __m64 v16; // mm2
  __m64 *v17; // esi
  __m64 *v18; // edi
  int v19; // ecx
  __m64 v20; // mm7
  __m64 v21; // mm5
  __m64 v22; // mm1
  __m64 v23; // mm2
  __m64 v24; // mm4
  __m64 *v25; // esi
  __m64 *v26; // edi
  int v27; // ecx
  __m64 v28; // mm7
  __m64 v29; // mm1
  __m64 v30; // mm2

  if ( (dword_CBBA4 & 4) != 0 )
    goto LABEL_24;
  if ( dword_57338 == 0 )
    goto LABEL_9;
  v2 = a1 + 3072;
  v3 = a2;
  v4 = 0;
  while ( 1 )
  {
    v5 = _m_por((__m64)v2->m64_u64, v2[1]);
    if ( _mm_cvtsi64_si32(_m_por(v5, _m_psrlqi(v5, 0x20u))) != 0 )
      break;
    v2 += 2;
    v6 = v3 <= 4;
    v3 -= 4;
    if ( v6 )
    {
      v4 = 1;
      break;
    }
  }
  if ( v4 == 0 )
  {
    dword_57338 = 0;
LABEL_9:
    _m_empty();
    off_5732C();
    v7 = a1 + 3072;
    v8 = a2;
    v9 = 0;
    while ( 1 )
    {
      v10 = _m_por((__m64)v7->m64_u64, v7[1]);
      if ( _mm_cvtsi64_si32(_m_por(v10, _m_psrlqi(v10, 0x20u))) != 0 )
        break;
      v7 += 2;
      v6 = v8 <= 4;
      v8 -= 4;
      if ( v6 )
      {
        v9 = 1;
        break;
      }
    }
    if ( v9 != 0 )
      dword_57338 = 1;
    if ( (dword_CBBA4 & 0x200) == 0 )
    {
      v11 = a1 + 3072;
      v12 = a1 + 2048;
      v13 = a2;
      v14.m64_u64 = qword_CC3A8;
      do
      {
        v15 = _m_pmullw((__m64)v11->m64_u64, v14);
        v16 = _m_pmulhw((__m64)v11->m64_u64, v14);
        v12->m64_u64 = (unsigned __int64)_m_paddsw(
                                           _m_packssdw(
                                             _m_psradi(_m_punpcklwd(v15, v16), 9u),
                                             _m_psradi(_m_punpckhwd(v15, v16), 9u)),
                                           (__m64)v12->m64_u64);
        ++v11;
        ++v12;
        v6 = v13 <= 2;
        v13 -= 2;
      }
      while ( !v6 );
    }
    if ( (dword_CBBA4 & 0x100) == 0 )
    {
      v17 = a1 + 3072;
      v18 = a1 + 1024;
      v19 = a2;
      v20.m64_u64 = qword_CC390;
      v21 = _m_psrldi((__m64)-1LL, 0x10u);
      do
      {
        v22 = _m_pmullw((__m64)v17->m64_u64, v20);
        v23 = _m_pmulhw((__m64)v17->m64_u64, v20);
        v24 = _m_packssdw(_m_psradi(_m_punpcklwd(v22, v23), 9u), _m_psradi(_m_punpckhwd(v22, v23), 9u));
        v18->m64_u64 = (unsigned __int64)_m_paddsw(
                                           _m_paddsw(_m_pand(v24, v21), (__m64)v18->m64_u64),
                                           _m_psrldi(v24, 0x10u));
        ++v17;
        ++v18;
        v6 = v19 <= 2;
        v19 -= 2;
      }
      while ( !v6 );
    }
    if ( (dword_CBBA4 & 0x40) == 0 )
    {
      v25 = a1 + 3072;
      v26 = a1;
      v27 = a2;
      v28.m64_u64 = qword_CC3C0;
      do
      {
        v29 = _m_pmullw((__m64)v25->m64_u64, v28);
        v30 = _m_pmulhw((__m64)v25->m64_u64, v28);
        v26->m64_u64 = (unsigned __int64)_m_paddsw(
                                           _m_packssdw(
                                             _m_psradi(_m_punpcklwd(v29, v30), 9u),
                                             _m_psradi(_m_punpckhwd(v29, v30), 9u)),
                                           (__m64)v26->m64_u64);
        ++v25;
        ++v26;
        v6 = v27 <= 2;
        v27 -= 2;
      }
      while ( !v6 );
    }
  }
LABEL_24:
  _m_empty();
}

