// sub_39489 @ 0x39489 size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __fastcall sub_39489(int a1, __int16 a2, unsigned __int8 a3)
{
  __int16 v3; // ax

  v3 = sub_3940A(a1, a2, a3);
  if ( v3 >= 0 )
    return sub_391E9(v3);
  else
    return 0;
}

