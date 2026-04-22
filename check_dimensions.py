import cv2
img = cv2.imread('castle.png')
height, width, channels = img.shape
print(f"{height} +{width}+{channels}")
