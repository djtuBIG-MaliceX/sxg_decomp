// sub_10876 @ 0x10876 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
PVOID __stdcall sub_10876(SIZE_T NumberOfBytes, POOL_TYPE PoolType, ULONG Tag)
{
  PVOID PoolWithTag; // edx

  PoolWithTag = ExAllocatePoolWithTag(PoolType, NumberOfBytes, Tag);
  if ( PoolWithTag != nullptr )
    memset(PoolWithTag, 0, NumberOfBytes);
  return PoolWithTag;
}

