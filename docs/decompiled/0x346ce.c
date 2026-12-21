// sub_346CE @ 0x346ce size 0x40
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_346CE(int a1)
{
  int v1; // eax

  v1 = a1;
  LOWORD(a1) = *(_WORD *)(a1 + 18);
  if ( *(_BYTE *)(*(_DWORD *)(v1 + 36) + 7) == 0 )
    LOWORD(a1) = word_F511C + a1;
  return sub_3465C((unsigned __int16)(*(_WORD *)(v1 + 20) + *(_WORD *)(v1 + 24) + *(_WORD *)(v1 + 58)) + a1, v1);
}

