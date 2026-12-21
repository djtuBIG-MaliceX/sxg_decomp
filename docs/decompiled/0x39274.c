// sub_39274 @ 0x39274 size 0x68
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_39274@<ax>(unsigned __int8 a1@<al>, int a2@<edx>)
{
  char *v2; // ecx
  int v3; // eax
  __int16 v4; // bx
  __int16 v5; // di
  int i; // esi
  __int16 v7; // ax

  v2 = &byte_CF260[288 * a1 + 224];
  v3 = *(_DWORD *)v2;
  v4 = 256;
  v5 = -1;
  while ( v3 != 0 )
  {
    *(_BYTE *)(v3 + 142) = 0;
    v3 = *(_DWORD *)(v3 + 40);
  }
  for ( i = *(_DWORD *)v2; i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 142) == 0 && *(_BYTE *)(i + 7) != 0 && *(_BYTE *)(i + 8) == 0 )
    {
      v7 = sub_39230((int)v2, a2, (char *)i);
      if ( v7 < v4 )
      {
        v5 = *(_WORD *)i;
        v4 = v7;
      }
    }
  }
  return v5;
}

