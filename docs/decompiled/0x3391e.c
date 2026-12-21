// sub_3391E @ 0x3391e size 0x46
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3391E(char a1, _BYTE *a2)
{
  int result; // eax
  bool v3; // zf

  result = (int)a2;
  v3 = (a2[179] & 4) == 0;
  a2[181] = a1;
  if ( !v3 && a2[47] == 1 && a2[177] == 0 )
  {
    if ( a2[178] == 1 )
    {
      return sub_337AA((int)a2, a1);
    }
    else if ( a2[178] == 5 )
    {
      return sub_39DDD(a1, a2);
    }
  }
  return result;
}

