#ifndef STATISTICS_SERVICE_H
#define STATISTICS_SERVICE_H

#include <string>
#include <vector>

int demSoTu(const std::string& text);
int demKyTuKhongKhoangTrang(const std::string& text);
int tongSoTu(const std::vector<std::string>& contents);
double trungBinhSoTu(const std::vector<std::string>& contents);
std::string tuXuatHienNhieuNhat(const std::vector<std::string>& contents);

#endif
