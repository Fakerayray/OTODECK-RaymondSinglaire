/*
  ==============================================================================

    PlaylistComponent.cpp
    Created: 15 Aug 2023 4:59:38pm
    Author:  Liu Junhua

  ==============================================================================
*/

#include <JuceHeader.h>
#include "PlaylistComponent.h"

//==============================================================================
PlaylistComponent::PlaylistComponent()
{
   
    // In your constructor, you should add any child components, and
    // initialise any special settings that your component needs.
    tableComponent.getHeader().addColumn("Track title", 1, 350);
    tableComponent.getHeader().addColumn("Add in", 2, 150);
    tableComponent.getHeader().addColumn("Remove", 3, 150);
    
    tableComponent.setModel(this);
    
    addAndMakeVisible(tableComponent);
    addAndMakeVisible(LoadButton);
    LoadButton.addListener(this);
}

PlaylistComponent::~PlaylistComponent()
{
}

void PlaylistComponent::paint (juce::Graphics& g)
{
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */

    //g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));   // clear the background
    g.fillAll(Colours::pink);
    g.setColour (juce::Colours::grey);
    g.drawRect (getLocalBounds(), 1);   // draw an outline around the component

    g.setColour (juce::Colours::white);
    g.setFont (14.0f);
    g.drawText ("PlaylistComponent", getLocalBounds(),
                juce::Justification::centred, true);   // draw some placeholder text
}

void PlaylistComponent::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..
    double rowH = getHeight() / 7;
    LoadButton.setBounds(0, rowH+100, getWidth() / 2, rowH);
    tableComponent.setBounds(0, 0, getWidth(), getHeight());

}

int PlaylistComponent::getNumRows(){
    return tracknames.size();
}
void PlaylistComponent::paintRowBackground(Graphics & g, int rowNumber, int width, int height, bool rowIsSelected){
    if (rowIsSelected) {
        g.fillAll(Colours::orange);
    }else{
        g.fillAll(Colours::pink);
    }
}
void PlaylistComponent::paintCell(Graphics & g, int rowNumber, int columnId, int width, int height, bool rowIsSelected){
    
    if (columnId == 1) {
        g.drawText(tracknames[rowNumber], 2, 0, width - 4, height, Justification::centredLeft, true);
    }
}

Component* PlaylistComponent::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component *existingComponentToUpdate) {
    if (columnId == 2) {
        if (existingComponentToUpdate == nullptr) {
            TextButton* btn = new TextButton{ "Playlist" };
            String id{ std::to_string(rowNumber) };
            btn->setComponentID(id);

            btn->addListener(this);
            existingComponentToUpdate = btn;
            btn->onClick = [this, rowNumber] {loadtrackPlaylist(rowNumber);  };
        }
    }
 
    if (columnId == 3) {
        if (existingComponentToUpdate == nullptr) {
            TextButton* btn = new TextButton{ "Delete" };
            String id{ std::to_string(rowNumber) };
            btn->setComponentID(id);

            btn->addListener(this);
            existingComponentToUpdate = btn;
            btn->onClick = [this, rowNumber] {deletetrack(rowNumber);  };
        }
    }
    return existingComponentToUpdate;
}


void PlaylistComponent::buttonClicked(Button * button) {
    if (button == &LoadButton)
    {
        auto fileChooserFlags =
            FileBrowserComponent::canSelectFiles;
        fChooser.launchAsync(fileChooserFlags, [this](const FileChooser& chooser)
            {
                trackinfo = chooser.getResults();
                if (trackinfo.size() > 0 && tracknames.size() < 5)
                {
                    for (const auto& file : trackinfo)
                    {
                        String fullPath = file.getFullPathName();
                        trackpaths.add(fullPath);
                        // Find the position of the last '/' character in the full path
                        int lastSlashPos = fullPath.lastIndexOf("/");
                        if (lastSlashPos == -1) // Handle the case where '/' is not found
                            lastSlashPos = fullPath.lastIndexOf("\\");

                        // Extract the substring starting from the position after the last '/'
                        String fileName = fullPath.substring(lastSlashPos + 1);
                        fileName = fileName.trim();

                        DBG("Filename: " + fileName);

                        tracknames.add(fileName);
                        tableComponent.updateContent();
                    }
                }
                
            });

    }
    
}

void PlaylistComponent::loadtrackPlaylist(int rowNumber) {
    String paths = trackpaths[rowNumber];
    songtracks.add(trackpaths[rowNumber]);
}

void PlaylistComponent::deletetrack(int rowNumber) {
    tracknames.remove(rowNumber);
    trackpaths.remove(rowNumber);
    tableComponent.updateContent();
}
