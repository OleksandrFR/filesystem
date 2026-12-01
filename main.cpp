#include <iostream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;
using namespace std;

enum class Category{
    Images,
    Documents,
    Audio,
    Videos,
    Archives,
    Unknown,
    Folder
};

Category getCategory(const fs::path& path ){
                if(fs::is_directory(path)){
                    return Category::Folder;
                }
                else if (fs::is_regular_file(path)) {

                const auto extension = path.extension();
                if(extension == ".jpg" || extension == ".png" || extension == ".jpeg"){
                    return Category::Images;
                }
                else if(extension == ".pdf" || extension == ".docx" || extension == ".txt"){
                   return Category::Documents;
                }
                else if(extension == ".mp3" || extension == ".wav" || extension == ".flac"){
                    return Category::Audio;
                }
                else if(extension == ".mp4" || extension == ".mkv" || extension == ".avi"){
                    return Category::Videos;
                }
                else if(extension == ".7z" || extension == ".rar" || extension == ".zip") {
                    return Category::Archives;
                }
                else{
                    return Category::Unknown;
                }
            }
        else{
           return Category::Unknown;
        }
}
int main(){
    
    return 0;
}