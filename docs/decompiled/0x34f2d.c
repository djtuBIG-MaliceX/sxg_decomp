// sub_34F2D @ 0x34f2d size 0x4a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_34F2D(unsigned __int8 *a1)
{
  char result; // al

  if ( (a1[326] & 1) != 0 )
    result = sub_3431F((int)&byte_CF260[288 * a1[320]]);
  if ( (a1[326] & 0x20) != 0 )
    result = sub_34342(a1[321] + 2);
  a1[326] = 0;
  return result;
}

