#include <iostream>
#include "opencv2/opencv.hpp"
#include "face.h"
#include "config.h"

using namespace std;
using namespace cv;
using namespace aip;

int main()
{
    VideoCapture cap(0);
	if(!cap.isOpened())
	{
		cout << "Camera open failed!" << endl;
		return -1;
	}
	
	Mat img;
	Mat grayImg;
	Mat equalizeImg;
	
	CascadeClassifier classifier("/usr/share/opencv/haarcascades/haarcascade_frontalface_alt2.xml");
	
	vector<Rect> allFace;
	Mat faceImg;
	vector<uchar> jpgBuf;
	
    aip::Face client(BaiduConfig::APP_ID, BaiduConfig::API_KEY, BaiduConfig::SECRET_KEY);
	
	std::string base64Img;
	
	Json::Value result;
	
	time_t sec;
	tm * local_time;
	char buffer[64] = {0};
	
    for(;;)
    {
    	cap >> img;
    	cvtColor(img, grayImg, CV_BGR2GRAY);
    	equalizeHist(grayImg, equalizeImg);
    	classifier.detectMultiScale(equalizeImg, allFace);
    	
    	if(allFace.size())
    	{
    		rectangle(equalizeImg, allFace[0], Scalar(255,255,255));
    		faceImg = equalizeImg(allFace[0]);
    		imencode(".jpg", faceImg, jpgBuf);
    		
    		base64Img = base64_encode((char*)jpgBuf.data(), jpgBuf.size());
    		 
    		result = client.search(base64Img, "BASE64", "Teacher01", aip::null);
    		
			if( !result["result"].isNull() )
			{
				if(result["result"]["user_list"][0]["score"].asInt() > 80)
				{
					sec = time(NULL);
					local_time = localtime(&sec);
					strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_time);
					cout << result["result"]["user_list"][0]["user_id"] << "," << std::string(buffer) << endl;
					putText(equalizeImg, result["result"]["user_list"][0]["user_id"].asString(), 
					Point(0, 50), FONT_HERSHEY_SIMPLEX, 1.0, (255,255,255));
					putText(equalizeImg, std::string(buffer), 
					Point(0, 100), FONT_HERSHEY_SIMPLEX, 1.0, (255,255,255));
				}
			}
    	}
    	
		imshow("video", equalizeImg);
		waitKey(40);
	}
	return 0;
}
