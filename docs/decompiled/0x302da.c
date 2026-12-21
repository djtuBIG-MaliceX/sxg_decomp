// sub_302DA @ 0x302da size 0x18
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 sub_302DA()
{
  __int16 result; // ax
  __int16 v5; // [esp-2h] [ebp-6h]

  __asm { pushfw }
  result = v5;
  if ( (v5 & 0x200) != 0 )
    _disable();
  return result;
}

