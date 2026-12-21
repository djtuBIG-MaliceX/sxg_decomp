// sub_3489F @ 0x3489f size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3489F(_BYTE *a1)
{
  char result; // al

  a1[1] = a1[104];
  a1[2] = a1[105];
  a1[3] = a1[106];
  result = sub_34818((int)a1);
  if ( a1[7] > 1u )
    return sub_347BA((int)a1);
  return result;
}

