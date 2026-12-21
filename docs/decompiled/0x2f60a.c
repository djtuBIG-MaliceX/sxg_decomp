// sub_2F60A @ 0x2f60a size 0x180
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl __spoils<edx,ecx> sub_2F60A(__m64 *a1, int a2)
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
  __m64 v15; // mm5
  __m64 v16; // mm1
  __m64 v17; // mm2
  __m64 v18; // mm4
  __m64 *v19; // esi
  __m64 *v20; // edi
  int v21; // ecx
  __m64 v22; // mm7
  __m64 v23; // mm1
  __m64 v24; // mm2

  if ( (dword_CBBA4 & 2) == 0 )
  {
    if ( dword_57334 != 0 )
    {
      v2 = a1 + 2048;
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
      if ( v4 != 0 )
        goto LABEL_21;
      dword_57334 = 0;
    }
    _m_empty();
    off_57328[0]();
    v7 = a1 + 2048;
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
      dword_57334 = 1;
    if ( (dword_CBBA4 & 0x80) == 0 )
    {
      v11 = a1 + 2048;
      v12 = a1 + 1024;
      v13 = a2;
      v14.m64_u64 = qword_CC388;
      v15 = _m_psrldi((__m64)-1LL, 0x10u);
      do
      {
        v16 = _m_pmullw((__m64)v11->m64_u64, v14);
        v17 = _m_pmulhw((__m64)v11->m64_u64, v14);
        v18 = _m_packssdw(_m_psradi(_m_punpcklwd(v16, v17), 9u), _m_psradi(_m_punpckhwd(v16, v17), 9u));
        v12->m64_u64 = (unsigned __int64)_m_paddsw(
                                           _m_paddsw(_m_pand(v18, v15), (__m64)v12->m64_u64),
                                           _m_psrldi(v18, 0x10u));
        ++v11;
        ++v12;
        v6 = v13 <= 2;
        v13 -= 2;
      }
      while ( !v6 );
    }
    if ( (dword_CBBA4 & 0x20) == 0 )
    {
      v19 = a1 + 2048;
      v20 = a1;
      v21 = a2;
      v22.m64_u64 = qword_CC3B8;
      do
      {
        v23 = _m_pmullw((__m64)v19->m64_u64, v22);
        v24 = _m_pmulhw((__m64)v19->m64_u64, v22);
        v20->m64_u64 = (unsigned __int64)_m_paddsw(
                                           _m_packssdw(
                                             _m_psradi(_m_punpcklwd(v23, v24), 9u),
                                             _m_psradi(_m_punpckhwd(v23, v24), 9u)),
                                           (__m64)v20->m64_u64);
        ++v19;
        ++v20;
        v6 = v21 <= 2;
        v21 -= 2;
      }
      while ( !v6 );
    }
LABEL_21:
    _m_empty();
  }
}

