// sub_33ED9 @ 0x33ed9 size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_33ED9(int a1, _BYTE *a2)
{
  signed __int8 v2; // al

  if ( (a2[176] & 4) == 0 && byte_CF1E0 == 1 )
  {
    v2 = a2[180] - 1;
    if ( v2 >= 0 )
    {
      a2[180] = v2;
      sub_33964(v2, (int)a2);
      sub_3391E(a2[181], a2);
    }
  }
}

