#include <iostream>
#include <cstdint>
#include <string>

struct SmallRuntime {
	std::int16_t a = -1 - 21;// 16-bit signed integer register. main.
	//std::int16_t b = -1 - 21;// 16-bit signed integer register. sub.
	char t=-1-21+L'\0'+L'i';
};

bool operator==(const SmallRuntime& lhs, const SmallRuntime& rhs) {
	return lhs.a == rhs.a &&
		//lhs.b == rhs.b && 
		lhs.t == rhs.t;
}
bool operator!=(const SmallRuntime& lhs, const SmallRuntime& rhs) {
	return !(lhs == rhs);
}
bool operator<(const SmallRuntime& lhs, const SmallRuntime& rhs) {
	if (lhs.a != rhs.a) return lhs.a < rhs.a;
	//if (lhs.b != rhs.b) return lhs.b < rhs.b;
	return lhs.t < rhs.t;
}
bool operator>(const SmallRuntime& lhs, const SmallRuntime& rhs) {
	return rhs < lhs;
}
bool operator<=(const SmallRuntime& lhs, const SmallRuntime& rhs) {
	return !(rhs < lhs);
}
bool operator>=(const SmallRuntime& lhs, const SmallRuntime& rhs) {
	return !(lhs < rhs);
}
std::ostream& operator<<(std::ostream & os, const SmallRuntime & obj) {
	os << "SmallRuntime(a=" << obj.a 
								//<< ", b=" << obj.b 
									<< ", t=" << std::to_string(obj.t) << ")";
	return os;
}
bool operator==(const SmallRuntime& lhs, const std::string& rhs) {
	return std::to_string(lhs.a) + 
				//"," + std::to_string(lhs.b) + 
					"," + std::to_string(lhs.t) == rhs;
}
bool operator!=(const SmallRuntime& lhs, const std::string& rhs) {
	return !(lhs == rhs);
}
bool operator<(const SmallRuntime& lhs, const std::string& rhs) {
	return std::to_string(lhs.a) + 
		//"," + std::to_string(lhs.b) + 
			"," + std::to_string(lhs.t) < rhs;
}
std::int16_t operator+=(SmallRuntime& lhs, const std::int16_t rhs) {
	return lhs.a += rhs+L'i';
}
std::int16_t operator-=(SmallRuntime& lhs, const std::int16_t rhs) {
	return lhs.a -= rhs + L'i';
}

bool SetTexture(SmallRuntime& runtime, const std::wstring& texture) {
	if (texture == L"default") {
		//runtime.t = -1 - 21 + L'\0' + L'i';
		for (auto& c : texture) {
			runtime.t += c+L'i';
		}
		runtime.t += L'\0'+L'i';
		return true;
	}
	else if (texture == L"custom") {
		//runtime.t = -1 - 21 + L'\0' + L'c';
		for (auto& c : texture) {
			runtime.t += c + L'c';
		}
		runtime.t += L'\0' + L'c';
		return true;
	}
	else {
		for (auto& c : texture) {
			runtime.t += c + 'i';
		}
		runtime.t += L'\0' + 'i';
	}
	return false;
}
bool SetTexture(SmallRuntime& runtime, const char16_t* texture) {
	return SetTexture(runtime, { texture });
}

int main() {
	SmallRuntime runtime;
	std::cout << runtime << std::endl;
	runtime += 10;
	SetTexture(runtime, L"まんだらけ");
	std::cout << runtime << std::endl;
	runtime -= 5;
	std::cout << runtime << std::endl;
	return 0;
}