// sub_3FEA8 @ 0x3fea8 size 0x9c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_3FEA8(unsigned __int8 *a1)
{
  unsigned __int8 v2; // al
  unsigned __int8 v3; // bl
  unsigned __int8 v4; // al
  char *v5; // esi
  unsigned __int8 result; // al
  char *v7; // esi
  unsigned __int8 v8; // [esp+17h] [ebp+Bh]

  v2 = sub_2FB2E(a1[310] | ((a1[307] | ((a1[306] | 0x4C00) << 8)) << 8));
  v3 = a1[342];
  v8 = v2;
  sub_3FD81(a1, 0xCu);
  v4 = byte_502C8[v8];
  if ( v4 < 0x40u )
  {
    v5 = &byte_CF260[288 * v4];
    sub_376C6(v5);
    sub_3431F((int)v5);
  }
  result = byte_502C8[v3];
  if ( result < 0x40u )
  {
    v7 = &byte_CF260[288 * result];
    sub_376C6(v7);
    return sub_3431F((int)v7);
  }
  return result;
}

