local jolk_file, err_msg = io.popen("./build/jolk ./small.jo", "r")
if not jolk_file then error(err_msg) end

local output = jolk_file:read("a")
print(output)
