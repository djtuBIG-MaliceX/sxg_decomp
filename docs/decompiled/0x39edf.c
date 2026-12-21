// sub_39EDF @ 0x39edf size 0xa2
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_39EDF(int a1, int a2)
{
  unsigned __int8 v2; // al
  unsigned __int16 v3; // ax
  char *v5; // edx
  int v6; // edi
  unsigned __int8 v7; // al

  v2 = *(_BYTE *)(a1 + 252);
  if ( v2 == 0xFF )
    return 0;
  v3 = *(_WORD *)(sub_39E97(v2) + 2 * *(unsigned __int8 *)(a2 + 1));
  if ( v3 == 0xFFFF )
    return 0;
  v6 = sub_39EBB(v3, *(_DWORD *)(a1 + 248));
  *((_DWORD *)v5 + 8) = v6;
  if ( byte_CF1E0 != 1 || *(_BYTE *)(a1 + 7) != 1 )
  {
    v7 = *v5;
    if ( (unsigned __int8)*v5 >= 0xDu && v7 <= 0x5Bu )
    {
      *((_DWORD *)v5 + 7) = *(_DWORD *)(a1 + 244) + 16 * (v7 - 13);
      return (*(_BYTE *)(v6 + 16) != 0xFF) + 1;
    }
    if ( byte_CF1E0 != 1 )
    {
      *((_DWORD *)v5 + 7) = v6;
      return (*(_BYTE *)(v6 + 16) != 0xFF) + 1;
    }
    if ( *(_BYTE *)(a1 + 252) >= 0x33u )
    {
      *((_DWORD *)v5 + 7) = &unk_4E440;
      return (*(_BYTE *)(v6 + 16) != 0xFF) + 1;
    }
  }
  *((_DWORD *)v5 + 7) = &unk_4E430;
  return (*(_BYTE *)(v6 + 16) != 0xFF) + 1;
}

