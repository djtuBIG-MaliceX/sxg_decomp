// sub_3CCB7 @ 0x3ccb7 size 0x90
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3CCB7(int a1)
{
  int v1; // edi
  char *v2; // esi
  char v3; // bl
  char v4; // [esp+Fh] [ebp-1h]

  v1 = a1;
  v2 = &byte_CF260[288 * *(unsigned __int8 *)(a1 + 320)];
  if ( (*(_BYTE *)(a1 + 304) & 0xF0) != 0 )
  {
    v3 = HIBYTE(a1);
  }
  else
  {
    v3 = v2[104];
    HIBYTE(a1) = v2[105];
    v4 = v2[106];
  }
  if ( v2[7] == v2[254] )
  {
    v2[104] = v2[1];
    v2[105] = v2[2];
    v2[106] = v2[3];
  }
  else
  {
    sub_34BF2(v2);
    if ( (*(_BYTE *)(v1 + 304) & 0xF0) == 0x10 )
      sub_34D0D((unsigned __int8 *)v2);
  }
  if ( (*(_BYTE *)(v1 + 304) & 0xF0) == 0 )
  {
    v2[105] = HIBYTE(a1);
    v2[104] = v3;
    v2[106] = v4;
  }
}

