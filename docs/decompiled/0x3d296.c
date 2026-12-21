// sub_3D296 @ 0x3d296 size 0x7f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __thiscall sub_3D296(char *this)
{
  char v1; // bl
  unsigned __int16 v2; // ax
  char *v3; // esi
  int i; // edi
  char *v5; // eax

  v1 = *(this + 331);
  LOBYTE(v2) = *(this + 330) & 0xF;
  if ( v1 != 0 && ((unsigned __int8)v1 < 0x20u || (unsigned __int8)v1 > 0x3Fu) && (unsigned __int8)v1 < 0x60u )
  {
    v3 = &byte_502C8[(unsigned __int8)v2];
    for ( i = 4; i != 0; --i )
    {
      v2 = (unsigned __int8)*v3;
      if ( v2 < 0x7Fu )
      {
        v5 = &byte_CF260[288 * (unsigned __int8)*v3];
        if ( v5[89] != v1 )
        {
          v5[195] = 0;
          v5[89] = v1;
        }
        v5[93] = 0;
        v5[94] = 0;
        v5[95] = 0;
        v5[90] = 64;
        v5[91] = 64;
        v5[92] = 64;
        LOBYTE(v2) = sub_3431F((int)v5);
      }
      v3 += 16;
    }
  }
  return v2;
}

