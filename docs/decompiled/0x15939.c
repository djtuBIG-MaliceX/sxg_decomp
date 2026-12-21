// sub_15939 @ 0x15939 size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *sub_15939()
{
  bool v0; // zf
  char *result; // eax

  v0 = sub_15447("waveset") == 1;
  result = aSxgbin41Tbl;
  if ( !v0 )
    return aSxgbin21Tbl;
  return result;
}

