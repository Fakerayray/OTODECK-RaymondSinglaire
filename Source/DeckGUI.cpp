/*
  ==============================================================================

    DeckGUI.cpp
    Created: 13 Mar 2020 6:44:48pm
    Author:  matthew

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "DeckGUI.h"
#include "PlaylistComponent.h"

//==============================================================================
DeckGUI::DeckGUI(DJAudioPlayer* _player, 
                 PlaylistComponent* _playlistComponent,
                AudioFormatManager & 	formatManagerToUse,
                AudioThumbnailCache & 	cacheToUse
           ) : player(_player), 
               playlistComponent(_playlistComponent),
               waveformDisplay(formatManagerToUse, cacheToUse)
              
               
{
    addAndMakeVisible(loadButton);

    //Task 2
    addAndMakeVisible(playButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(nextButton);
    
       
    addAndMakeVisible(volSlider);
    addAndMakeVisible(speedSlider);
    addAndMakeVisible(posSlider);
    //
    addAndMakeVisible(waveformDisplay);
    //Task 3
    addAndMakeVisible(currentTrack);
    //
    loadButton.addListener(this);

    //Task 2
    //added assets folder to store image icons for play and stop button 
    //load all the images from the assets
    auto playImage = ImageCache::getFromMemory(BinaryData::playbuttonicon_png, 
        BinaryData::playbuttonicon_pngSize);
    auto stopImage = ImageCache::getFromMemory(BinaryData::stopbuttonicon_png,
        BinaryData::stopbuttonicon_pngSize);
    playButton.addListener(this);
    stopButton.addListener(this);
    nextButton.addListener(this);
    //set the images into the imagebuttons
    playButton.setImages(true, true, true, playImage, 0.5f, 
        Colours::transparentBlack, playImage, 1.0f, 
        Colours::transparentBlack, playImage, 0.5f, 
        Colours::transparentBlack, 0.0f);
    stopButton.setImages(true, true, true, stopImage, 0.5f,
        Colours::transparentBlack, stopImage, 1.0f,
        Colours::transparentBlack, stopImage, 0.5f,
        Colours::transparentBlack, 0.0f);
    
    

    volSlider.addListener(this);
    speedSlider.addListener(this);
    posSlider.addListener(this);


    volSlider.setRange(0.0, 1.0);
    speedSlider.setRange(0.0, 100.0);
    posSlider.setRange(0.0, 1.0);
    //changing the slider style to different variations
    volSlider.setSliderStyle(juce::Slider::LinearVertical);
    speedSlider.setSliderStyle(juce::Slider::Rotary);

    startTimer(500);

    //setting the text for the button labels
    volSliderName.setText("Volume", NotificationType::dontSendNotification);
    volSliderName.attachToComponent(&volSlider, false);
    speedSliderName.setText("Speed", NotificationType::dontSendNotification);
    speedSliderName.attachToComponent(&speedSlider, false);
    
    currentTrack.setText("Empty", NotificationType::dontSendNotification);
    //
}

DeckGUI::~DeckGUI()
{
    stopTimer();
}

void DeckGUI::paint (Graphics& g)
{
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */
    //setting the background all to pink
    g.fillAll(Colours::pink);
    g.setColour (Colours::grey);
    g.drawRect (getLocalBounds(), 1);   // draw an outline around the component

    g.setColour (Colours::white);
    g.setFont (14.0f);
    
}
//Task 2 / 3
//modifying the entire layout of the deck
void DeckGUI::resized()
{
    double rowH = getHeight() / 7; 
    
    waveformDisplay.setBounds(0, 0, getWidth(), rowH * 3);
    posSlider.setBounds(0, rowH * 3, getWidth(), rowH);
    volSlider.setBounds(0, rowH * 4, getWidth()/2, rowH*2);
    speedSlider.setBounds(getWidth()/2, rowH * 4, getWidth()/2, rowH*2);
    playButton.setBounds(0, rowH * 6, getWidth()/8, rowH);
    stopButton.setBounds(getWidth()/8, rowH * 6, getWidth()/8, rowH);
    nextButton.setBounds(getWidth() / 4, rowH * 6, getWidth() / 7, rowH);
    loadButton.setBounds(getWidth()/2.5, rowH * 6, getWidth()/7, rowH);
    currentTrack.setBounds(loadButton.getRight() + 10, loadButton.getY(), getWidth() - (loadButton.getRight() + 10), loadButton.getHeight());

    volSliderName.setCentreRelative(0.53f, 0.55f);
    speedSliderName.setCentreRelative(1.03f, 0.55f);
    

}
//

void DeckGUI::buttonClicked(Button* button)
{
    if (button == &playButton)
    {
        std::cout << "Play button was clicked " << std::endl;
        player->start();
    }
     if (button == &stopButton)
    {
        std::cout << "Stop button was clicked " << std::endl;
        player->stop();

    }
       if (button == &loadButton)
    {
        auto fileChooserFlags = 
        FileBrowserComponent::canSelectFiles;
        fChooser.launchAsync(fileChooserFlags, [this](const FileChooser& chooser)
        {
            player->loadURL(URL{chooser.getResult()});
            // and now the waveformDisplay as well
            waveformDisplay.loadURL(URL{chooser.getResult()}); 
            //Task 3
            //Tell the user what song is currently playing
            currentTrack.setText("Playing.. " + chooser.getResult().getFileName(), NotificationType::dontSendNotification);
        });
    }
     //adds in the next song that the user has added into the playlist from the selection of tracks below
     if (button == &nextButton)
     {
         URL fileURL = URL{ File{playlistComponent->songtracks[0] } };
         player->loadURL(fileURL);
         waveformDisplay.loadURL(fileURL);
         //remove the song in the playlist once it has been played
         playlistComponent->songtracks.remove(playlistComponent->songtracks.begin());
         currentTrack.setText("Playing.. " + fileURL.getFileName(), NotificationType::dontSendNotification);
     }
}

void DeckGUI::sliderValueChanged (Slider *slider)
{
    if (slider == &volSlider)
    {
        player->setGain(slider->getValue());
    }

    if (slider == &speedSlider)
    {
        player->setSpeed(slider->getValue());
    }
    
    if (slider == &posSlider)
    {
        player->setPositionRelative(slider->getValue());
    }
    
    
}

bool DeckGUI::isInterestedInFileDrag (const StringArray &files)
{
  std::cout << "DeckGUI::isInterestedInFileDrag" << std::endl;
  return true; 
}

void DeckGUI::filesDropped (const StringArray &files, int x, int y)
{
  std::cout << "DeckGUI::filesDropped" << std::endl;
  if (files.size() == 1)
  {
    player->loadURL(URL{File{files[0]}});
  }
}

void DeckGUI::timerCallback()
{
    //std::cout << "DeckGUI::timerCallback" << std::endl;
    waveformDisplay.setPositionRelative(
            player->getPositionRelative());
}


    

