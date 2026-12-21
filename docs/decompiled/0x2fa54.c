// sub_2FA54 @ 0x2fa54 size 0x46
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_2FA54(char a1, int a2)
{
  int v2; // ecx
  _DWORD *v3; // esi
  int v4; // edi
  _BYTE *i; // edx

  v2 = *(_DWORD *)dword_E8C80;
  v3 = *(_DWORD **)(dword_E8C80 + 12);
  v4 = *(_DWORD *)(dword_E8C80 + 8);
  if ( *(_DWORD *)dword_E8C80 != 0 )
  {
    for ( i = (_BYTE *)(*(_DWORD *)(dword_E8C80 + 4) + 2); ; i += 4 )
    {
      --v2;
      if ( *i == a1 )
        break;
      if ( v2 == 0 )
        return 0;
    }
    while ( v4 != 0 )
    {
      --v4;
      if ( *v3 == a2 )
        return 1;
      ++v3;
    }
  }
  return 0;
}

