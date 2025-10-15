// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameInstance.h"
#include "Student.h"

UMyGameInstance::UMyGameInstance()
{

}

void UMyGameInstance::Init()
{
	Super::Init();

	//데이터 생성.
	FStudentData RawDataSource(15,TEXT("한승헌"));

	//저장 경로 설정.
	const FString SavedPath = FPaths::Combine(FPlatformMisc::ProjectDir(),TEXT("Saved"));

	UE_LOG(LogTemp, Log, TEXT("저장할 파일 폴더: %s"),
		*SavedPath);

	{
		//저장할 파일 이름.
		const FString RawDataFileName("RawData.bin");
		FString RawDataAbsolutePath 
			= FPaths::Combine(SavedPath, RawDataFileName);

		UE_LOG(LogTemp, Log, TEXT("저장할 파일 전체 경로: %s"),
			*RawDataAbsolutePath);

		//경로 조정.
		FPaths::MakeStandardFilename(RawDataAbsolutePath);

		UE_LOG(LogTemp, Log, TEXT("변경할 파일 전체 경로 : %s"), *RawDataAbsolutePath);

		//파일 저장.
		//FArchive* RawFileWriter =
		//IFileManager::Get().CreateFileWriter(*RawDataAbsolutePath);

		//if (RawFileWriter != nullptr)
		//{
		//	*RawFileWriter << RawDataSource;
		//	RawFileWriter->Close();
		//	delete RawFileWriter;
		//	RawFileWriter = nullptr;

		//}

		//파일 읽기
		FStudentData RawDataDerialized;
		FArchive* RawFileReader 
			= IFileManager::Get().CreateFileReader(*RawDataAbsolutePath);

		if (RawFileReader != nullptr)
		{
			*RawFileReader << RawDataDerialized;

			RawFileReader->Close();
			delete RawFileReader;
			RawFileReader = nullptr;

			UE_LOG(LogTemp, Log, TEXT("[RawData] 이름: %s, 순번: %d"),
				*RawDataDerialized.Name,
				RawDataDerialized.Order);
		}
	}

	//UObject 객체 생성.
	StudentSource = NewObject<UStudent>();
	StudentSource->SetName(TEXT("한승헌"));
	StudentSource->SetOrder(15);

	{
		//파일 저장.
		//경로 설정.
		const FString ObjectDataFileName(TEXT("ObjectData.bin"));
		FString ObjectAbsolutePath
			= FPaths::Combine(*SavedPath, *ObjectDataFileName);
		FPaths::MakeStandardFilename(ObjectAbsolutePath);

		//파일 저장.
		TUniquePtr<FArchive> FileWriter 
			= TUniquePtr<FArchive>(IFileManager::Get().CreateFileWriter(*ObjectAbsolutePath));

		//UObject -> Byte Array -> File.
		TArray<uint8> BufferArray;

		//전달된 배열에 데이터 쓰는 기능 제공.
		FMemoryWriter MemoryWriter(BufferArray);
		StudentSource->Serialize(MemoryWriter);

		if (FileWriter != nullptr)
		{	
			//문제있는 코드 UObject-> FArchove로 바로 전달이 안됨.
			//*FileWriter << StudentSource;

			*FileWriter << BufferArray;
			FileWriter->Close();
		}

		//UObject 파일 읽기
		//File > ByteArray > UObject로 즉 역순으로.
		TArray<uint8> BufferArrayFromFile;
		TUniquePtr<FArchive> FileReader =
			TUniquePtr<FArchive>(IFileManager::Get().CreateFileReader(*ObjectAbsolutePath));

		if (FileReader != nullptr)
		{
			*FileReader << BufferArrayFromFile;

			FileReader->Close();
		}

		StudentSource->SetName(TEXT(" "));
		StudentSource->SetOrder(0);

		//ByteArray > UObject.
		FMemoryReader MemoryReader(BufferArrayFromFile);
		StudentSource->Serialize(MemoryReader);

		//불러온 데이터 출력하기.
		UE_LOG(LogTemp, Log, TEXT("이름: %s, 순번: %d"),
			*StudentSource->GetName(),
			StudentSource->GetOrder()
		);
	}
}
