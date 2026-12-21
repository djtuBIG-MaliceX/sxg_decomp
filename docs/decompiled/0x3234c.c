// sub_3234C @ 0x3234c size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3234C(unsigned __int8 a1, unsigned __int8 a2, int a3, int a4)
{
  int v4; // esi
  unsigned __int8 v5; // al
  unsigned __int8 i; // bl

  if ( a1 < 0x40u )
  {
    v4 = 65 * a1;
    v5 = byte_F34D0[v4];
    for ( i = 1; v5 != 127; ++i )
    {
      (*(&off_4DF74 + a2))((int)&byte_CF260[288 * v5], a3, a4);
      v5 = byte_F34D0[i + v4];
    }
  }
}

