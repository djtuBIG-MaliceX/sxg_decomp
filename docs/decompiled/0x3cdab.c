// sub_3CDAB @ 0x3cdab size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3CDAB(_BYTE *a1, _BYTE *a2, unsigned __int16 a3)
{
  int i; // esi

  if ( a3 != 0 )
  {
    for ( i = a3; i != 0; --i )
      *a2++ = *a1++;
  }
}

