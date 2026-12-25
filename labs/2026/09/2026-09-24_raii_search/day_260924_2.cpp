/*RAII思想学习*/
#include <iostream>
#include <vector>
#include <ostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <system_error>
/*RAII周期学习*/
bool SaveSample(const std::vector<double>& values, const std::string& filename);


class DataBatch
{
    public:
        DataBatch(const std::vector<double> &v): voltages(v)
        {
            std::cout << "构建采样对象" << std::endl;
        }
        ~DataBatch()
        {
            std::cout << "析构采样对象" << std::endl;
        }
        bool empty() const
        {
            return voltages.empty();
        }
        void writeTo(std::ostream &os) const
        {
            for (const auto &v : voltages)
            {
                os << v << " ";
            }
            os << std::endl;
        }

    private:
        std::vector <double> voltages;
};

int main(int argc, char* argv[])
{
    // 默认输出到可重新生成的目录，也允许调用方指定输出位置
    const std::filesystem::path outputDirectory = argc > 1
        ? std::filesystem::path(argv[1])
        : std::filesystem::path("generated/2026-09-24");
    std::error_code directoryError;
    std::filesystem::create_directories(outputDirectory, directoryError);
    if (directoryError)
    {
        std::cerr << "无法创建输出目录: " << outputDirectory
                  << "，原因: " << directoryError.message() << std::endl;
        return 1;
    }

    std::vector<std::vector<double>> voltages = {
        {},
        {3.72},
        {3.6, 3.6, 3.6},
        {3.7, 3.65, 3.80, 3.75},
        {4.2, 4.0, 3.8}
    };
    int i=0;
    for (const auto& v : voltages)
    {
        std::cout<<"开始调用"<<std::endl;
        const auto outputFile = outputDirectory / ("sample_" + std::to_string(i++) + ".txt");
        const bool success = SaveSample(v, outputFile.string());
        std::cout<<"调用已结束，返回值为"<<success<<std::endl;
    }
    return 0;
}
bool SaveSample(const std::vector<double>& values, const std::string& filename)
{
    DataBatch sample(values);
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "无法打开文件: " << filename << std::endl;
        return false;
    }
    file<<"开始处理\n";

    if(sample.empty())
    {
        file<<"数据为空\n";
        std::cerr << "输入向量为空，无法保存采样数据,准备提前返回。" << std::endl;
        return false;
    }
    std::cout << "保存采样数据到文件: " << filename << std::endl;
    sample.writeTo(file);
    file<<"处理完成\n";

    std::cout<<"正常返回\n";
    return true;
}
