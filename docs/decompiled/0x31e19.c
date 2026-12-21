// sub_31E19 @ 0x31e19 size 0xbb
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_31E19(int a1)
{
  int v1; // ebx
  void *v2; // edi
  int v3; // eax
  int v4; // eax
  unsigned int v5; // [esp+Ch] [ebp-4h]

  v5 = 0;
  v1 = a1 + 256;
  do
  {
    if ( *(_WORD *)(a1 + 2 * v5) != 0xFFFF )
    {
      v2 = *(void **)v1;
      sub_3149E(
        *(unsigned __int8 *)(*(_DWORD *)v1 + 22)
      + ((*(unsigned __int8 *)(*(_DWORD *)v1 + 21)
        + ((*(unsigned __int8 *)(*(_DWORD *)v1 + 20) + (*(unsigned __int8 *)(*(_DWORD *)v1 + 19) << 8)) << 8)) << 8));
      sub_27F17(v2);
      ++dword_E8B1C;
    }
    ++v5;
    v1 += 4;
  }
  while ( v5 < 0x80 );
  byte_E8A20[*(unsigned __int16 *)(a1 + 776)] = 0;
  v3 = *(_DWORD *)(a1 + 780);
  if ( v3 != 0 )
    *(_DWORD *)(v3 + 784) = *(_DWORD *)(a1 + 784);
  else
    dword_E8A10 = *(_DWORD *)(a1 + 784);
  v4 = *(_DWORD *)(a1 + 784);
  if ( v4 != 0 )
    *(_DWORD *)(v4 + 780) = *(_DWORD *)(a1 + 780);
  sub_27F17((void *)a1);
  ++dword_E8B1C;
}

