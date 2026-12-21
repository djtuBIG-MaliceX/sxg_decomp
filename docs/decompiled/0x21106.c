// sub_21106 @ 0x21106 size 0x4d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_21106(unsigned __int16 a1, __int16 a2)
{
  double v2; // st7
  int v3; // eax
  char v4; // [esp+4h] [ebp-4h]

  v4 = byte_4CBC0[192 * (unsigned __int8)byte_CB908 + a1];
  if ( v4 != -1 )
  {
    v2 = sub_20D1B(a2, v4);
    v3 = a1;
    flt_CC070[v3] = v2;
    flt_CBBB8[v3] = v2;
    sub_20D88(a1);
  }
}

