// sub_16226 @ 0x16226 size 0x96
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16226(int a1)
{
  int result; // eax

  if ( dword_57238 == 1 )
  {
    result = a1;
    if ( (*(_BYTE *)(a1 + 450803) & 0x40) != 0 )
      *(int *)((char *)&dword_6E0FC + a1) = (int)sub_20927;
    else
      *(int *)((char *)&dword_6E0FC + a1) = (int)nullsub_2;
    *(int *)((char *)&dword_6E100 + a1) = (int)sub_18D6E;
    *(int *)((char *)&dword_6E104 + a1) = (int)sub_18DBA;
    *(_DWORD *)(a1 + 65568) = 8;
  }
  else
  {
    result = dword_57238 - 2;
    if ( dword_57238 == 2 )
    {
      result = a1;
      if ( (*(_BYTE *)(a1 + 450803) & 0x40) != 0 )
        *(int *)((char *)&dword_6E0FC + a1) = (int)sub_21153;
      else
        *(int *)((char *)&dword_6E0FC + a1) = (int)nullsub_2;
      *(int *)((char *)&dword_6E100 + a1) = (int)sub_1926A;
      *(int *)((char *)&dword_6E104 + a1) = (int)sub_19366;
      *(_DWORD *)(a1 + 65568) = 4;
    }
  }
  return result;
}

