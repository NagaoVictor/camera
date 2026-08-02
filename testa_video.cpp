#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    // Varre de 0 a 30 para achar onde o libcamera mapeou o V4L2
    for (int i = 0; i < 35; i++) {
        cv::VideoCapture cap(i);
        if (cap.isOpened()) {
            std::cout << "[+] Câmera aberta com sucesso no indice /dev/video" << i << std::endl;
            cv::Mat frame;
            cap >> frame;
            if (!frame.empty()) {
                std::cout << "[+] Frame capturado com sucesso! Resolucao: " << frame.cols << "x" << frame.rows << std::endl;
                cv::imwrite("teste_frame.jpg", frame);
                std::cout << "[+] Imagem 'teste_frame.jpg' salva!" << std::endl;
                cap.release();
                return 0;
            } else {
                std::cout << "[-] Índice " << i << " abriu, mas o frame veio vazio." << std::endl;
            }
            cap.release();
        }
    }
    std::cout << "[-] Nenhuma câmera ativa encontrada nos índices de 0 a 34." << std::endl;
    return 0;
}