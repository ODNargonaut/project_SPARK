// 
template <typename T>
std::vector<String> array_keys(T& arr)
{
  std::vector<String> keys;
  
  for (auto& [key, value] : arr)
    keys.push_back(key);

  return keys;
}
