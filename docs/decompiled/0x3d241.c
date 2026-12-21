// sub_3D241 @ 0x3d241 size 0x55
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int16 __usercall sub_3D241@<ax>(int a1@<eax>)
{
  char *v1; // esi
  int i; // edi
  unsigned __int16 result; // ax
  char *v4; // eax

  v1 = &byte_502C8[*(_BYTE *)(a1 + 330) & 0xF];
  for ( i = 4; i != 0; --i )
  {
    result = (unsigned __int8)*v1;
    if ( result < 0x7Fu )
    {
      v4 = &byte_CF260[288 * (unsigned __int8)*v1];
      v4[73] = 0;
      v4[74] = 0;
      v4[75] = 0;
      v4[70] = 64;
      v4[71] = 64;
      v4[72] = 64;
      result = sub_3431F((int)v4);
    }
    v1 += 16;
  }
  return result;
}

