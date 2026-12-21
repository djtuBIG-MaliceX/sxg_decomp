// sub_39D3B @ 0x39d3b size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_39D3B(unsigned __int8 a1)
{
  int v1; // eax
  int v2; // eax
  char result; // al

  if ( byte_CF1E0 != 0 )
  {
    result = byte_CF1E0 - 1;
    if ( byte_CF1E0 == 1 )
    {
      v1 = sub_3AF5F(
             *((_BYTE *)&unk_CF200 + 7 * a1),
             *((_BYTE *)&unk_CF200 + 7 * a1 + 1),
             *((_BYTE *)&unk_CF200 + 7 * a1 + 2));
      LOWORD(v1) = (unsigned __int8)v1;
      return sub_39BAD((int)&byte_E6280[1264 * a1], v1);
    }
  }
  else
  {
    v2 = sub_3AF5F(
           *((_BYTE *)&unk_CF200 + 7 * a1),
           *((_BYTE *)&unk_CF200 + 7 * a1 + 1),
           *((_BYTE *)&unk_CF200 + 7 * a1 + 2));
    LOWORD(v2) = (unsigned __int8)v2;
    return sub_39C26(&byte_E6280[1264 * a1], v2);
  }
  return result;
}

