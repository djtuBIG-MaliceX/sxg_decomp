// sub_37448 @ 0x37448 size 0xd8
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_37448(int a1)
{
  int v1; // ebx
  int v2; // eax
  __int16 v3; // bp
  int v4; // edi

  v1 = 0;
  if ( *(_BYTE *)(a1 + 40) != 0 )
  {
    v2 = (*(__int16 *)(a1 + 110) - 0x2000) / 256;
    if ( (_WORD)v2 != 0 )
    {
      if ( (v2 & 0x8000u) != 0 )
        v2 = (*(__int16 *)(a1 + 110) - 0x2000) / -256;
      v1 = (__int16)(*(char *)(a1 + 40) * (_WORD)v2) / 256;
    }
  }
  v3 = *(unsigned __int8 *)(a1 + 107);
  if ( *(_BYTE *)(a1 + 107) != 0 )
  {
    v4 = *(_DWORD *)(a1 + 232);
    if ( v4 != 0 && *(_BYTE *)(v4 + 2) == 0xFF )
      *(_BYTE *)(a1 + 34) += *(_BYTE *)(v4 + 88);
    v1 += v3 * *(char *)(a1 + 34) / 1024;
  }
  if ( *(_BYTE *)(a1 + 109) != 0 )
    v1 += *(unsigned __int8 *)(a1 + 109) * *(char *)(a1 + 75) / 1024;
  if ( *(_BYTE *)(a1 + 194) != 0 )
    v1 += *(unsigned __int8 *)(a1 + 194) * *(char *)(a1 + 88) / 1024;
  if ( *(_BYTE *)(a1 + 195) != 0 )
    LOWORD(v1) = *(unsigned __int8 *)(a1 + 195) * *(char *)(a1 + 95) / 1024 + v1;
  if ( (__int16)v1 > 127 )
    LOBYTE(v1) = 127;
  return v1;
}

