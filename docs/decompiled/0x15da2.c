// sub_15DA2 @ 0x15da2 size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_15DA2(int a1)
{
  int v1; // ecx
  char v2; // al

  v1 = 0;
  while ( 1 )
  {
    v2 = *(_BYTE *)(v1 + a1);
    if ( v2 == 0 )
      break;
    if ( v2 >= 32 && v2 != 127 && ++v1 < 16 )
      continue;
    return 0;
  }
  return 1;
}

