// sub_36BFC @ 0x36bfc size 0x5c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_36BFC@<al>(int a1@<ecx>, int a2@<esi>)
{
  int i; // eax
  int j; // edx
  __int16 v5; // ax
  __int16 *v6; // ecx

  for ( i = *(_DWORD *)(a1 + 224); ; i = *(_DWORD *)(i + 40) )
  {
    if ( i == 0 )
      return 0;
    if ( *(_BYTE *)(i + 8) != 0 && *(_BYTE *)(i + 126) == *(_BYTE *)(a1 + 193) )
      break;
  }
  LOWORD(j) = *(unsigned __int8 *)(i + 128);
  v5 = *(_WORD *)i;
  if ( (_WORD)j != 0 )
  {
    v6 = (__int16 *)(a2 + 18);
    for ( j = (unsigned __int16)j; j != 0; --j )
    {
      *v6 = v5;
      v5 = word_D3B02[74 * v5];
      ++v6;
    }
  }
  sub_3A133(a2, 0);
  return 1;
}

