// sub_39F81 @ 0x39f81 size 0x24
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void *__stdcall sub_39F81(int a1, unsigned __int8 a2)
{
  unsigned __int16 v2; // ax

  v2 = *(_WORD *)(a1 + 2 * a2);
  if ( v2 == 0xFFFF )
    return &unk_4E430;
  else
    return (void *)sub_39EBB(v2, a1);
}

