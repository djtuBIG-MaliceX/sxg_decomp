// sub_32712 @ 0x32712 size 0x96
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_32712()
{
  __int16 v0; // si
  int v1; // ebx
  signed __int16 i; // di
  _BYTE *v3; // edi
  int result; // eax

  v0 = 0;
  sub_3178E(0, 0, 1u);
  sub_35687();
  sub_3178E(12, 0, 0);
  sub_3178E(13, 0, 0);
  sub_3178E(14, 0, 0);
  v1 = 1088;
  do
  {
    for ( i = 0; i < 512; ++i )
      sub_3178E(v1, i, 0);
    v1 += 64;
  }
  while ( (unsigned __int16)v1 < 0x600u );
  v3 = &unk_D3AFC;
  do
  {
    *v3 &= ~1u;
    sub_3178E(1280, v0, 0xFEu);
    sub_3178E(1281, v0, 0xFFu);
    result = sub_3178E(1472, v0++, 0xFFu);
    v3 += 148;
  }
  while ( v0 < 512 );
  return result;
}

