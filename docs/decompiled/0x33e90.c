// sub_33E90 @ 0x33e90 size 0x49
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_33E90(int a1, _BYTE *a2)
{
  unsigned __int8 *v3; // ecx
  unsigned __int8 v4; // [esp+10h] [ebp+Ch]

  if ( (a2[176] & 4) == 0 && byte_CF1E0 == 1 )
  {
    v3 = a2 + 180;
    v4 = a2[180] + 1;
    if ( v4 <= 0x7Fu )
    {
      *v3 = v4;
      sub_33964(v4, (int)a2);
      sub_3391E(a2[181], a2);
    }
  }
}

