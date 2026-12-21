// sub_2F521 @ 0x2f521 size 0xe9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl __spoils<edx,ecx> sub_2F521(__m64 *a1, int a2)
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

  if ( (dword_CBBA4 & 1) == 0 )
  {
    if ( dword_57330 != 0 )
    {
      v2 = a1 + 1024;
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
        goto LABEL_18;
      dword_57330 = 0;
    }
    _m_empty();
    off_57324[0]();
    v7 = a1 + 1024;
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
      dword_57330 = 1;
    if ( (dword_CBBA4 & 0x10) == 0 )
    {
      v11 = a1 + 1024;
      v12 = a1;
      v13 = a2;
      do
      {
        v12->m64_u64 = (unsigned __int64)_m_paddsw((__m64)v11->m64_u64, (__m64)v12->m64_u64);
        ++v11;
        ++v12;
        v6 = v13 <= 2;
        v13 -= 2;
      }
      while ( !v6 );
    }
LABEL_18:
    _m_empty();
  }
}

